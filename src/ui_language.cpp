// SPDX-License-Identifier: GPL-3.0-or-later

#include "ui_language.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QEvent>
#include <QHash>
#include <QLocale>
#include <QMutex>
#include <QPointer>
#include <QRegularExpression>
#include <QSet>
#include <QTranslator>

#include <algorithm>
#include <cstdio>

namespace {

const QString kResourceDir = QStringLiteral(":/i18n/");
const QString kAppPrefix = QStringLiteral("notepatra_");
const QString kQtPrefix = QStringLiteral("qtbase_");
const QString kSuffix = QStringLiteral(".qm");

// Display order of the Language combo (the owner-approved Preferences
// layout). Only an ordering hint: what is offered comes from the resource
// listing, and a bundled code missing here is appended after these.
const QStringList kDisplayOrder = {
    QStringLiteral("zh_CN"), QStringLiteral("ja"), QStringLiteral("ko"), QStringLiteral("hi"),
    QStringLiteral("fr"),    QStringLiteral("es"), QStringLiteral("de"), QStringLiteral("pt_BR"),
    QStringLiteral("ru")};

// The one translator Notepatra installs. It holds the catalogues of the
// language in effect (searched in Qt's order: the last loaded first) and
// answers every tr() itself, so it can tell later which message a string on
// screen came from, which is what switching the language live needs
// (ui_retranslate.cpp): every message is translated once per language and
// the same QString (the same shared data) is handed out each time, so a
// widget's text that shares that data is known to be that message, never a
// file name or anything else that happens to read the same. Strings built
// from a translation (.arg(), concatenation) are new data; only their
// template is known (retranslatedTemplate).
class LiveTranslator : public QTranslator {
public:
    explicit LiveTranslator(QObject *parent) : QTranslator(parent) {}
    ~LiveTranslator() override { qDeleteAll(m_catalogues); }

    bool isEmpty() const override { return false; }

    QString translate(const char *context, const char *source, const char *disambiguation,
                      int n) const override {
        if (!source || !*source) return QString();
        QMutexLocker lock(&m_mutex);
        if (n >= 0) {  // %n messages: a form per count, filled in by Qt; not tracked
            for (const QTranslator *t : m_catalogues) {
                const QString r = t->translate(context, source, disambiguation, n);
                if (!r.isNull()) return r;
            }
            return QString();
        }
        return cachedLocked(m_code, keyOf(context, source, disambiguation));
    }

    // Replaces the catalogues (the first in `catalogues` is searched first).
    void setLanguage(const QString &code, const QList<QTranslator *> &catalogues) {
        QMutexLocker lock(&m_mutex);
        qDeleteAll(m_catalogues);
        m_catalogues = catalogues;
        // A language's cache is kept across switches: the widgets still
        // showing its strings are found through it.
        m_code = code;
    }

    bool retranslated(const QString &shown, QString *now) const {
        if (shown.isEmpty()) return false;
        QMutexLocker lock(&m_mutex);
        const auto it = m_origin.constFind(shown.constData());
        if (it == m_origin.cend()) return false;
        // The same data, not only the same text: a cached string is never
        // freed, so its address cannot have been reused by another string.
        const auto lang = m_cache.constFind(it->code);
        if (lang == m_cache.cend()) return false;
        const auto cached = lang->constFind(it->key);
        if (cached == lang->cend() || !cached->isSharedWith(shown)) return false;
        *now = cachedLocked(m_code, it->key);
        return true;
    }

    bool retranslatedTemplate(const QString &shownWhole, const QString &fromCode,
                              const QStringList &contexts, QString *now) const {
        // Leading and trailing blanks added around a translation ("  " +
        // tr("Terminal — %1")) are kept as they are.
        int lead = 0, trail = 0;
        while (lead < shownWhole.size() && shownWhole.at(lead).isSpace()) ++lead;
        while (trail < shownWhole.size() - lead && shownWhole.at(shownWhole.size() - 1 - trail).isSpace())
            ++trail;
        const QString shown = shownWhole.mid(lead, shownWhole.size() - lead - trail);
        if (shown.isEmpty() || contexts.isEmpty()) return false;
        QMutexLocker lock(&m_mutex);
        const QVector<Template> &templates = templatesLocked(fromCode);
        if (lead || trail) {
            // A whole translation with blanks around it ("  " + tr("SQL
            // Formatter")): a message of the class that built the widget (the
            // innermost one not Qt's), never one of a window further out,
            // whose words a literal of the panel may happen to read as.
            const QList<QByteArray> keys = m_reverse.value(fromCode).value(shown);
            static const QRegularExpression qtClass(QStringLiteral("^Q[A-Z]"));
            for (const QString &context : contexts) {
                if (qtClass.match(context).hasMatch()) continue;
                const QByteArray prefix = context.toUtf8() + '\x01';
                QString found;
                bool ambiguous = false;
                for (const QByteArray &key : keys) {
                    if (!key.startsWith(prefix)) continue;
                    const QString t = cachedLocked(m_code, key);
                    ambiguous = ambiguous || (!found.isNull() && t != found);
                    found = t;
                }
                if (ambiguous || found.isNull()) break;
                *now = shownWhole.left(lead) + found + shownWhole.right(trail);
                return true;
            }
        }
        for (const QString &context : contexts) {  // innermost class first
            const QByteArray ctx = context.toUtf8();
            const Template *found = nullptr;
            QRegularExpressionMatch foundMatch;
            bool ambiguous = false;
            for (const Template &t : templates) {
                if (t.context != ctx || !shown.startsWith(t.prefix)) continue;
                const QRegularExpressionMatch m = t.re.match(shown);
                if (!m.hasMatch()) continue;
                if (found && cachedLocked(m_code, found->key) != cachedLocked(m_code, t.key)) {
                    ambiguous = true;
                    break;
                }
                found = &t;
                foundMatch = m;
            }
            if (ambiguous) return false;
            if (!found) continue;
            QHash<int, QString> args;
            for (int number : found->numbers) {
                QString arg = foundMatch.captured(QStringLiteral("p%1").arg(number));
                // A key sequence in the old language's words ("Strg+Q").
                QString keys;
                if (keysLocked(arg, fromCode, &keys)) arg = keys;
                args.insert(number, arg);
            }
            *now = shownWhole.left(lead) + substitute(cachedLocked(m_code, found->key), args) +
                   shownWhole.right(trail);
            return true;
        }
        return false;
    }

    bool retranslatedKeys(const QString &shown, const QString &fromCode, QString *now) const {
        QMutexLocker lock(&m_mutex);
        return keysLocked(shown, fromCode, now);
    }

private:
    struct Origin {
        QString code;
        QByteArray key;
    };
    struct Template {
        QByteArray key, context;
        QString prefix;  // the literal text before the first placeholder
        QRegularExpression re;
        QVector<int> numbers;
    };

    static QByteArray keyOf(const char *context, const char *source, const char *disambiguation) {
        QByteArray k(context ? context : "");
        k += '\x01';
        k += source;
        k += '\x01';
        if (disambiguation) k += disambiguation;
        return k;
    }

    QString cachedLocked(const QString &code, const QByteArray &key) const {
        QHash<QByteArray, QString> &lang = m_cache[code];
        const auto it = lang.constFind(key);
        if (it != lang.cend()) return *it;
        const QList<QByteArray> parts = key.split('\x01');
        const QByteArray context = parts.value(0), source = parts.value(1), dis = parts.value(2);
        QString r;
        if (code == m_code) {
            for (const QTranslator *t : m_catalogues) {
                r = t->translate(context.constData(), source.constData(),
                                 dis.isEmpty() ? nullptr : dis.constData(), -1);
                if (!r.isNull()) break;
            }
        }
        if (r.isNull()) r = QString::fromUtf8(source);
        // A source text built at run time could grow the cache without end;
        // past a generous bound, strings are handed out untracked.
        if (r.isEmpty() || m_origin.size() > 200000) return r;
        lang.insert(key, r);
        m_origin.insert(r.constData(), Origin{code, key});
        return r;
    }

    // "Strg+Umschalt+S" (QKeySequence::NativeText in German): every key name
    // Qt translated (context "QShortcut") put back in the language now in
    // effect. Only text shaped as one key sequence: modifiers Qt named, joined
    // by '+', then a key Qt named or a short key ("S", "F3", "/"). On macOS
    // the modifiers are symbols with no '+' ("⇧⌘Space"): only the key name.
    bool keysLocked(const QString &shown, const QString &fromCode, QString *now) const {
        static const QString kMacModifiers = QStringLiteral("\u2303\u2325\u21E7\u2318");
        int glyphs = 0;
        while (glyphs < shown.size() && kMacModifiers.contains(shown.at(glyphs))) ++glyphs;
        const bool mac = glyphs > 0 && glyphs < shown.size() && !shown.contains(QLatin1Char('+'));
        if (shown.isEmpty() || shown.size() > 60 || (!mac && !shown.contains(QLatin1Char('+'))))
            return false;
        static const QByteArray kContext("QShortcut");
        static const QList<QByteArray> kModifiers{"Ctrl", "Shift", "Alt", "Meta"};
        // Names as shown in `fromCode`, then any language's, then the sources.
        // A name two keys share there ("Return" and "Enter" are both 回车 in
        // Chinese) is left alone when the two differ in the new language.
        QHash<QString, QByteArray> names;
        QSet<QString> ambiguous;
        auto collect = [&](const QHash<QByteArray, QString> &lang, bool translated) {
            QHash<QString, QByteArray> here;
            for (auto it = lang.cbegin(); it != lang.cend(); ++it) {
                if (!it.key().startsWith(kContext + '\x01')) continue;
                const QString text = translated ? it.value()
                                                : QString::fromUtf8(it.key().split('\x01').value(1));
                const auto seen = here.constFind(text);
                if (seen != here.cend() && cachedLocked(m_code, *seen) != cachedLocked(m_code, it.key()))
                    ambiguous.insert(text);
                here.insert(text, it.key());
            }
            for (auto it = here.cbegin(); it != here.cend(); ++it)
                if (!names.contains(it.key())) names.insert(it.key(), it.value());
        };
        // A copy: cachedLocked() may add to m_cache while this runs.
        const QHash<QString, QHash<QByteArray, QString>> caches = m_cache;
        collect(caches.value(fromCode), true);
        for (auto it = caches.cbegin(); it != caches.cend(); ++it) collect(it.value(), true);
        for (auto it = caches.cbegin(); it != caches.cend(); ++it) collect(it.value(), false);
        for (const QString &text : ambiguous) names.remove(text);
        if (mac) {
            const QString key = shown.mid(glyphs);
            const auto it = names.constFind(key);
            if (it == names.cend()) return false;
            const QString mapped = cachedLocked(m_code, it.value());
            if (mapped == key) return false;
            *now = shown.left(glyphs) + mapped;
            return true;
        }
        const QStringList tokens = shown.split(QLatin1Char('+'));
        if (tokens.size() < 2) return false;
        QString out;
        bool modifier = false, changed = false;
        for (int i = 0; i < tokens.size(); ++i) {
            const QString &t = tokens.at(i);
            const bool last = i == tokens.size() - 1;
            const auto it = names.constFind(t);
            if (it == names.cend()) {
                if (!last || t.isEmpty() || t.size() > 4 || t.contains(QLatin1Char(' '))) return false;
                out += t;
                continue;
            }
            const QByteArray source = it.value().split('\x01').value(1);
            if (!last && !kModifiers.contains(source)) return false;
            modifier = modifier || kModifiers.contains(source);
            const QString mapped = cachedLocked(m_code, it.value());
            changed = changed || mapped != t;
            out += mapped;
            if (!last) out += QLatin1Char('+');
        }
        if (!modifier || !changed) return false;
        *now = out;
        return true;
    }

    // "%1 of %2 files" -> \A(?<p1>.*?) of (?<p2>.*?) files\z. Only templates
    // with words of their own: a bare "%1 (%2)" would match anything.
    const QVector<Template> &templatesLocked(const QString &code) const {
        QVector<Template> &list = m_templates[code];
        const QHash<QByteArray, QString> lang = m_cache.value(code);
        if (m_templateCount.value(code, -1) == lang.size()) return list;
        list.clear();
        QHash<QString, QList<QByteArray>> &reverse = m_reverse[code];
        reverse.clear();
        for (auto it = lang.cbegin(); it != lang.cend(); ++it) reverse[it.value()].append(it.key());
        static const QRegularExpression placeholder(QStringLiteral("%L?(\\d{1,2})"));
        for (auto it = lang.cbegin(); it != lang.cend(); ++it) {
            const QString &text = it.value();
            if (!text.contains(QLatin1Char('%'))) continue;
            QString pattern = QStringLiteral("\\A");
            QString literal, prefix;
            QVector<int> numbers;
            int pos = 0;
            bool letters = false;
            QRegularExpressionMatchIterator mi = placeholder.globalMatch(text);
            while (mi.hasNext()) {
                const QRegularExpressionMatch m = mi.next();
                const int number = m.captured(1).toInt();
                if (number <= 0) continue;
                const QString lit = text.mid(pos, m.capturedStart() - pos);
                if (numbers.isEmpty()) prefix = lit;
                literal += lit;
                pattern += QRegularExpression::escape(lit);
                if (numbers.contains(number)) {
                    pattern += QStringLiteral("\\k<p%1>").arg(number);
                } else {
                    pattern += QStringLiteral("(?<p%1>.*?)").arg(number);
                    numbers.append(number);
                }
                pos = m.capturedEnd();
            }
            if (numbers.isEmpty()) continue;
            literal += text.mid(pos);
            pattern += QRegularExpression::escape(text.mid(pos)) + QStringLiteral("\\z");
            for (const QChar c : literal) letters = letters || c.isLetter();
            if (!letters) continue;
            Template t;
            t.key = it.key();
            t.context = it.key().left(it.key().indexOf('\x01'));
            t.prefix = prefix;
            t.re = QRegularExpression(pattern, QRegularExpression::DotMatchesEverythingOption);
            t.numbers = numbers;
            if (t.re.isValid()) list.append(t);
        }
        m_templateCount.insert(code, lang.size());
        return list;
    }

    // Puts the arguments into %1..%99 (and %L1) of another language's
    // template by number, so an argument that itself holds "%2" stays as it is.
    static QString substitute(const QString &text, const QHash<int, QString> &args) {
        QString out;
        for (int i = 0; i < text.size(); ++i) {
            if (text.at(i) == QLatin1Char('%')) {
                int j = i + 1;
                if (j < text.size() && text.at(j) == QLatin1Char('L')) ++j;
                int k = j;
                while (k < text.size() && k < j + 2 && text.at(k).isDigit() && text.at(k).unicode() < 128) ++k;
                const int number = k > j ? text.mid(j, k - j).toInt() : 0;
                if (number > 0 && args.contains(number)) {
                    out += args.value(number);
                    i = k - 1;
                    continue;
                }
            }
            out += text.at(i);
        }
        return out;
    }

    mutable QMutex m_mutex;
    QString m_code;
    QList<QTranslator *> m_catalogues;
    mutable QHash<QString, QHash<QByteArray, QString>> m_cache;  // code -> key -> text
    mutable QHash<const void *, Origin> m_origin;                 // text data -> message
    mutable QHash<QString, QVector<Template>> m_templates;
    mutable QHash<QString, QHash<QString, QList<QByteArray>>> m_reverse;  // code -> text -> messages
    mutable QHash<QString, int> m_templateCount;
};

QPointer<LiveTranslator> &liveTranslator() {
    static QPointer<LiveTranslator> t;
    return t;
}

QString &previousCode() {
    static QString code;
    return code;
}

QTranslator *loadCatalogue(const QString &file) {
    if (file.isEmpty() || !QFileInfo::exists(file)) return nullptr;
    auto *t = new QTranslator;
    if (!t->load(file) || t->isEmpty()) {
        delete t;
        return nullptr;
    }
    return t;
}

// The resource first; then NOTEPATRA_I18N_DIR (catalogues not compiled in:
// the pseudo-locale, or test binaries that do not embed the resource).
QString findCatalogue(const QString &prefix, const QString &code) {
    const QString name = prefix + code + kSuffix;
    if (QFileInfo::exists(kResourceDir + name)) return kResourceDir + name;
    const QString dir = qEnvironmentVariable("NOTEPATRA_I18N_DIR");
    if (!dir.isEmpty() && QFileInfo::exists(QDir(dir).filePath(name))) return QDir(dir).filePath(name);
    return QString();
}

bool validCode(const QString &code) {
    static const QRegularExpression re(QStringLiteral("^[a-z]{2,3}(_[A-Z]{2})?$"));
    return re.match(code).hasMatch();
}

// NOTEPATRA_UI_LANGUAGE=<code> installs that language as soon as the
// QCoreApplication exists, in the app and in every test binary that links
// this file, so the whole ctest suite can run translated without touching
// a test (scripts/i18n-suite.sh). One stderr line says it happened.
void installFromEnvironment() {
    const QString wanted = qEnvironmentVariable("NOTEPATRA_UI_LANGUAGE");
    auto *app = QCoreApplication::instance();
    if (wanted.isEmpty() || !app) return;
    const QString got = UiLanguage::install(*app, wanted);
    std::fprintf(stderr, "notepatra-i18n: NOTEPATRA_UI_LANGUAGE=%s -> %s installed in %s\n",
                 qPrintable(wanted), qPrintable(got),
                 qPrintable(QFileInfo(QCoreApplication::applicationFilePath()).fileName()));
}

}  // namespace

Q_COREAPP_STARTUP_FUNCTION(installFromEnvironment)

namespace UiLanguage {

QString englishCode() { return QStringLiteral("en"); }

QString startupCode(const QString &configured) {
    const QString env = qEnvironmentVariable("NOTEPATRA_UI_LANGUAGE");
    return env.isEmpty() ? configured : env;
}

QList<Language> availableLanguages() {
    QList<Language> out;
    const QStringList files = QDir(kResourceDir).entryList(
        {kAppPrefix + QStringLiteral("*") + kSuffix}, QDir::Files, QDir::Name);
    for (const QString &f : files) {
        const QString code = f.mid(kAppPrefix.size(), f.size() - kAppPrefix.size() - kSuffix.size());
        if (!validCode(code) || code == englishCode()) continue;
        const QLocale locale(code);
        QString native = locale.nativeLanguageName();
        // CLDR names plain "es" after Spain ("español de España"); the catalogue
        // is generic Spanish, so it is listed as "español".
        if (code == QLatin1String("es")) native = QStringLiteral("español");
        // A regional code whose language name does not say the region
        // ("português" for pt_BR) gets the region's own name: "português
        // (Brasil)". Chinese names its variants by script instead (简体中文).
        if (code.contains(QLatin1Char('_')) && locale.language() != QLocale::Chinese &&
            QLocale(code.section(QLatin1Char('_'), 0, 0)).nativeLanguageName() == native)
            native = QStringLiteral("%1 (%2)").arg(native, locale.nativeCountryName());
        out.append({code, native, QLocale::languageToString(locale.language())});
    }
    std::stable_sort(out.begin(), out.end(), [](const Language &a, const Language &b) {
        const int ia = kDisplayOrder.indexOf(a.code), ib = kDisplayOrder.indexOf(b.code);
        const int ka = ia < 0 ? kDisplayOrder.size() : ia, kb = ib < 0 ? kDisplayOrder.size() : ib;
        return ka != kb ? ka < kb : a.code < b.code;
    });
    return out;
}

QString displayName(const Language &language) {
    if (language.nativeName.isEmpty()) return language.englishName;
    if (language.englishName.isEmpty() || language.englishName == language.nativeName)
        return language.nativeName;
    return QStringLiteral("%1 (%2)").arg(language.nativeName, language.englishName);
}

static QString &inEffectCode() {
    static QString code;
    return code;
}

// The catalogues for `code`, the first to search first: qtbase_<code>,
// notepatra_<code>, then notepatra_en (English plural forms, so also the
// fallback for a %n message another language has not translated yet).
static QString loadCode(const QString &code, QList<QTranslator *> *catalogues) {
    if (QTranslator *english = loadCatalogue(findCatalogue(kAppPrefix, englishCode())))
        catalogues->prepend(english);
    QString wanted = code.trimmed();
    wanted.replace(QLatin1Char('-'), QLatin1Char('_'));
    if (wanted.isEmpty() || wanted == englishCode() || !validCode(wanted)) return englishCode();
    QTranslator *app = loadCatalogue(findCatalogue(kAppPrefix, wanted));
    if (!app) return englishCode();
    catalogues->prepend(app);
    // Qt's own strings (standard buttons, file dialogs, context menus):
    // Qt's vendored qtbase_<code>.qm, or for Hindi, which Qt 5.15 does not
    // translate, Notepatra's own (translations/qt/qtbase_hi.ts). A language
    // without one shows Qt's texts in English.
    if (QTranslator *qt = loadCatalogue(findCatalogue(kQtPrefix, wanted))) catalogues->prepend(qt);
    return wanted;
}

QString install(QCoreApplication &app, const QString &code) {
    QList<QTranslator *> catalogues;
    const QString got = loadCode(code, &catalogues);
    LiveTranslator *t = liveTranslator();
    if (t && t->parent() != &app) t = nullptr;  // a new application object (tests)
    const bool fresh = !t;
    if (fresh) {
        t = new LiveTranslator(&app);
        liveTranslator() = t;
    }
    t->setLanguage(got, catalogues);
    if (inEffectCode() != got) previousCode() = inEffectCode();
    inEffectCode() = got;
    // Installing sends QEvent::LanguageChange to every widget; a switch with
    // the translator already in place sends it the same way.
    if (fresh) {
        app.installTranslator(t);
    } else {
        QEvent change(QEvent::LanguageChange);
        QCoreApplication::sendEvent(&app, &change);
    }
    return got;
}

QString previous() { return previousCode(); }

bool retranslated(const QString &shown, QString *now) {
    const LiveTranslator *t = liveTranslator();
    return t && t->retranslated(shown, now);
}

bool retranslatedTemplate(const QString &shown, const QStringList &contexts, QString *now) {
    const LiveTranslator *t = liveTranslator();
    return t && !previousCode().isEmpty() &&
           t->retranslatedTemplate(shown, previousCode(), contexts, now);
}

bool retranslatedKeys(const QString &shown, QString *now) {
    const LiveTranslator *t = liveTranslator();
    return t && !previousCode().isEmpty() && t->retranslatedKeys(shown, previousCode(), now);
}

QString inEffect() { return inEffectCode(); }

}  // namespace UiLanguage
