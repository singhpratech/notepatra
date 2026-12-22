// SPDX-License-Identifier: GPL-3.0-or-later

#include "vkeyboard_layout.h"

#include <QFile>
#include <QMap>
#include <QSet>

#include <Qt>

namespace Vk {

namespace {

// Position, US base, US shifted.
struct UsKey {
    const char *pos;
    char base;
    char shift;
};

const UsKey kUs[] = {
    {"TLDE", '`', '~'},  {"AE01", '1', '!'}, {"AE02", '2', '@'},  {"AE03", '3', '#'},
    {"AE04", '4', '$'},  {"AE05", '5', '%'}, {"AE06", '6', '^'},  {"AE07", '7', '&'},
    {"AE08", '8', '*'},  {"AE09", '9', '('}, {"AE10", '0', ')'},  {"AE11", '-', '_'},
    {"AE12", '=', '+'},  {"AD01", 'q', 'Q'}, {"AD02", 'w', 'W'},  {"AD03", 'e', 'E'},
    {"AD04", 'r', 'R'},  {"AD05", 't', 'T'}, {"AD06", 'y', 'Y'},  {"AD07", 'u', 'U'},
    {"AD08", 'i', 'I'},  {"AD09", 'o', 'O'}, {"AD10", 'p', 'P'},  {"AD11", '[', '{'},
    {"AD12", ']', '}'},  {"BKSL", '\\', '|'}, {"AC01", 'a', 'A'}, {"AC02", 's', 'S'},
    {"AC03", 'd', 'D'},  {"AC04", 'f', 'F'}, {"AC05", 'g', 'G'},  {"AC06", 'h', 'H'},
    {"AC07", 'j', 'J'},  {"AC08", 'k', 'K'}, {"AC09", 'l', 'L'},  {"AC10", ';', ':'},
    {"AC11", '\'', '"'}, {"AB01", 'z', 'Z'}, {"AB02", 'x', 'X'},  {"AB03", 'c', 'C'},
    {"AB04", 'v', 'V'},  {"AB05", 'b', 'B'}, {"AB06", 'n', 'N'},  {"AB07", 'm', 'M'},
    {"AB08", ',', '<'},  {"AB09", '.', '>'}, {"AB10", '/', '?'},
};

const UsKey *usKey(const QString &pos) {
    for (const UsKey &k : kUs)
        if (pos == QLatin1String(k.pos)) return &k;
    return nullptr;
}

QString unescape(const QString &tok, bool *ok) {
    QString out;
    *ok = true;
    for (int i = 0; i < tok.size(); ++i) {
        const QChar c = tok.at(i);
        if (c != QLatin1Char('\\')) {
            out += c;
            continue;
        }
        if (++i >= tok.size()) {
            *ok = false;
            return out;
        }
        const QChar e = tok.at(i);
        if (e == QLatin1Char('s')) {
            out += QLatin1Char(' ');
        } else if (e == QLatin1Char('\\') || e == QLatin1Char('#')) {
            out += e;
        } else if (e == QLatin1Char('u') && i + 1 < tok.size() && tok.at(i + 1) == QLatin1Char('{')) {
            const int close = tok.indexOf(QLatin1Char('}'), i + 2);
            bool hex = false;
            const uint cp = close < 0 ? 0 : tok.mid(i + 2, close - i - 2).toUInt(&hex, 16);
            if (!hex || cp == 0 || cp > 0x10FFFF) {
                *ok = false;
                return out;
            }
            out += QString::fromUcs4(&cp, 1);
            i = close;
        } else {
            *ok = false;
            return out;
        }
    }
    return out;
}

bool parseToken(const QString &tok, KeyOut *o) {
    *o = KeyOut();
    if (tok == QLatin1String("--")) return true;
    QString body = tok;
    static const struct {
        const char *prefix;
        KeyOut::Kind kind;
    } kinds[] = {{"dead:", KeyOut::Dead}, {"voice:", KeyOut::Voice}, {"tone:", KeyOut::Tone}};
    for (const auto &k : kinds) {
        if (tok.startsWith(QLatin1String(k.prefix)) && tok.size() > int(qstrlen(k.prefix))) {
            o->kind = k.kind;
            body = tok.mid(int(qstrlen(k.prefix)));
            break;
        }
    }
    bool ok = false;
    o->text = unescape(body, &ok);
    if (o->kind == KeyOut::Tone)
        ok = ok && o->text.size() == 1 && o->text.at(0) >= QLatin1Char('1') &&
             o->text.at(0) <= QLatin1Char('5');
    return ok && !o->text.isEmpty();
}

}  // namespace

KeyOut Layout::out(const QString &pos, bool shift, bool altgr) const {
    const auto it = keys.constFind(pos);
    if (it == keys.constEnd()) return KeyOut();
    return it->level[(altgr ? 2 : 0) + (shift ? 1 : 0)];
}

Layout parseLayout(const QString &text, QString *error) {
    Layout l;
    const QStringList all = allPositions();
    const QSet<QString> positions(all.begin(), all.end());
    const auto fail = [&](int line, const QString &why) {
        if (error) *error = QStringLiteral("line %1: %2").arg(line).arg(why);
        return Layout();
    };
    const QStringList lines = text.split(QLatin1Char('\n'));
    for (int n = 0; n < lines.size(); ++n) {
        QString line = lines.at(n);
        if (line.endsWith(QLatin1Char('\r'))) line.chop(1);
        if (line.trimmed().isEmpty() || line.startsWith(QLatin1Char('#'))) continue;
        const int sp = line.indexOf(QLatin1Char(' '));
        const QString head = sp < 0 ? line : line.left(sp);
        const QString rest = sp < 0 ? QString() : line.mid(sp + 1).trimmed();
        if (positions.contains(head)) {
            if (l.keys.contains(head)) return fail(n + 1, QStringLiteral("duplicate key ") + head);
            const QStringList toks = rest.split(QLatin1Char(' '), Qt::SkipEmptyParts);
            if (toks.isEmpty() || toks.size() > 4)
                return fail(n + 1, QStringLiteral("a key needs 1 to 4 levels"));
            Key k;
            for (int i = 0; i < toks.size(); ++i)
                if (!parseToken(toks.at(i), &k.level[i]))
                    return fail(n + 1, QStringLiteral("bad token ") + toks.at(i));
            if (!k.level[2].isEmpty() || !k.level[3].isEmpty()) l.hasAltGr = true;
            l.keys.insert(head, k);
        } else if (head == QLatin1String("id")) {
            l.id = rest;
        } else if (head == QLatin1String("name")) {
            l.name = rest;
        } else if (head == QLatin1String("english")) {
            l.english = rest;
        } else if (head == QLatin1String("script")) {
            l.script = rest;
        } else if (head == QLatin1String("compose")) {
            l.compose = rest;
        } else if (head == QLatin1String("digits")) {
            if (rest != QLatin1String("native") && rest != QLatin1String("ascii"))
                return fail(n + 1, QStringLiteral("digits is native or ascii"));
            l.nativeDigits = rest == QLatin1String("native");
        } else if (head == QLatin1String("geometry")) {
            static const QMap<QString, Geometry> g = {{QStringLiteral("ansi"), Geometry::Ansi},
                                                      {QStringLiteral("iso"), Geometry::Iso},
                                                      {QStringLiteral("abnt2"), Geometry::Abnt2},
                                                      {QStringLiteral("jis"), Geometry::Jis}};
            if (!g.contains(rest)) return fail(n + 1, QStringLiteral("unknown geometry"));
            l.geometry = g.value(rest);
        } else if (head == QLatin1String("quick")) {
            for (const QString &t : rest.split(QLatin1Char(' '), Qt::SkipEmptyParts)) {
                KeyOut o;
                if (!parseToken(t, &o)) return fail(n + 1, QStringLiteral("bad token ") + t);
                l.quick.append(o);
            }
        } else {
            return fail(n + 1, QStringLiteral("unknown line ") + head);
        }
    }
    if (l.id.isEmpty() || l.name.isEmpty() || l.keys.isEmpty())
        return fail(lines.size(), QStringLiteral("id, name and keys are required"));
    // A key outside the drawn rows of its geometry could never be clicked.
    QSet<QString> drawn;
    for (const QStringList &r : rows(l.geometry))
        for (const QString &p : r) drawn.insert(p);
    for (auto it = l.keys.constBegin(); it != l.keys.constEnd(); ++it)
        if (!drawn.contains(it.key()))
            return fail(lines.size(), QStringLiteral("key %1 is not on this geometry").arg(it.key()));
    if (error) error->clear();
    return l;
}

QStringList layoutIds() {
    static const QStringList ids = [] {
        QStringList out;
        QFile f(QStringLiteral(":/keyboards/index.txt"));
        if (!f.open(QIODevice::ReadOnly)) return out;
        for (const QByteArray &raw : f.readAll().split('\n')) {
            const QString line = QString::fromUtf8(raw).trimmed();
            if (!line.isEmpty() && !line.startsWith(QLatin1Char('#'))) out << line;
        }
        return out;
    }();
    return ids;
}

const Layout &layout(const QString &id) {
    static QHash<QString, Layout> cache;
    static const Layout invalid;
    auto it = cache.find(id);
    if (it != cache.end()) return *it;
    if (!layoutIds().contains(id)) return invalid;
    QFile f(QStringLiteral(":/keyboards/%1.kbd").arg(id));
    Layout l;
    if (f.open(QIODevice::ReadOnly)) l = parseLayout(QString::fromUtf8(f.readAll()));
    if (l.id != id) l = Layout();
    return *cache.insert(id, l);
}

QString defaultLayoutFor(const QString &uiLanguage) {
    static const QMap<QString, QString> m = {
        {QStringLiteral("hi"), QStringLiteral("hi-inscript")},
        {QStringLiteral("ko"), QStringLiteral("ko-2set")},
        {QStringLiteral("ja"), QStringLiteral("ja-kana")},
        {QStringLiteral("zh"), QStringLiteral("zh-pinyin")},
        {QStringLiteral("fr"), QStringLiteral("fr-azerty")},
        {QStringLiteral("de"), QStringLiteral("de-qwertz")},
        {QStringLiteral("es"), QStringLiteral("es-es")},
        {QStringLiteral("pt"), QStringLiteral("pt-br")},
        {QStringLiteral("ru"), QStringLiteral("ru")}};
    const QString lang = uiLanguage.section(QLatin1Char('_'), 0, 0);
    return m.value(lang, QStringLiteral("en-us"));
}

QStringList scriptFamilies(const QString &script) {
    static const QHash<QString, QStringList> m = {
        {QStringLiteral("Deva"),
         {"Noto Sans Devanagari", "Nirmala UI", "Mangal", "Kohinoor Devanagari",
          "Devanagari Sangam MN", "Lohit Devanagari"}},
        {QStringLiteral("Beng"),
         {"Noto Sans Bengali", "Nirmala UI", "Vrinda", "Bangla Sangam MN", "Lohit Bengali"}},
        {QStringLiteral("Gujr"),
         {"Noto Sans Gujarati", "Nirmala UI", "Shruti", "Gujarati Sangam MN", "Lohit Gujarati"}},
        {QStringLiteral("Guru"),
         {"Noto Sans Gurmukhi", "Nirmala UI", "Raavi", "Gurmukhi Sangam MN", "Lohit Gurmukhi"}},
        {QStringLiteral("Taml"),
         {"Noto Sans Tamil", "Nirmala UI", "Latha", "Tamil Sangam MN", "Lohit Tamil"}},
        {QStringLiteral("Telu"),
         {"Noto Sans Telugu", "Nirmala UI", "Gautami", "Telugu Sangam MN", "Lohit Telugu"}},
        {QStringLiteral("Knda"),
         {"Noto Sans Kannada", "Nirmala UI", "Tunga", "Kannada Sangam MN", "Lohit Kannada"}},
        {QStringLiteral("Mlym"),
         {"Noto Sans Malayalam", "Nirmala UI", "Kartika", "Malayalam Sangam MN",
          "Lohit Malayalam"}},
        {QStringLiteral("Hang"),
         {"Noto Sans CJK KR", "Noto Sans KR", "Malgun Gothic", "Apple SD Gothic Neo"}},
        {QStringLiteral("Hira"),
         {"Noto Sans CJK JP", "Noto Sans JP", "Yu Gothic UI", "Meiryo", "Hiragino Sans"}},
        {QStringLiteral("Hans"),
         {"Noto Sans CJK SC", "Noto Sans SC", "Microsoft YaHei", "PingFang SC"}}};
    return m.value(script);
}

// ── Physical keys ───────────────────────────────────────────────────────────

QVector<QStringList> rows(Geometry g) {
    QStringList r0 = {"TLDE", "AE01", "AE02", "AE03", "AE04", "AE05", "AE06",
                      "AE07", "AE08", "AE09", "AE10", "AE11", "AE12"};
    QStringList r1 = {"AD01", "AD02", "AD03", "AD04", "AD05", "AD06",
                      "AD07", "AD08", "AD09", "AD10", "AD11", "AD12"};
    QStringList r2 = {"AC01", "AC02", "AC03", "AC04", "AC05", "AC06",
                      "AC07", "AC08", "AC09", "AC10", "AC11"};
    QStringList r3 = {"AB01", "AB02", "AB03", "AB04", "AB05",
                      "AB06", "AB07", "AB08", "AB09", "AB10"};
    if (g == Geometry::Ansi) {
        r1 << QStringLiteral("BKSL");
    } else {
        r2 << QStringLiteral("BKSL");
    }
    if (g == Geometry::Iso || g == Geometry::Abnt2) r3.prepend(QStringLiteral("LSGT"));
    if (g == Geometry::Abnt2 || g == Geometry::Jis) r3 << QStringLiteral("AB11");
    if (g == Geometry::Jis) r0 << QStringLiteral("AE13");
    return {r0, r1, r2, r3};
}

QStringList allPositions() {
    QStringList out;
    for (const UsKey &k : kUs) out << QLatin1String(k.pos);
    out << QStringLiteral("AE13") << QStringLiteral("LSGT") << QStringLiteral("AB11");
    return out;
}

QString usLabel(const QString &pos) {
    if (pos == QLatin1String("LSGT")) return QStringLiteral("<");
    if (pos == QLatin1String("AE13")) return QStringLiteral("¥");
    if (pos == QLatin1String("AB11")) return QStringLiteral("\\");
    const UsKey *k = usKey(pos);
    return k ? QString(QChar(k->base)).toUpper() : QString();
}

QString usChar(const QString &pos, bool shift) {
    if (pos == QLatin1String("LSGT")) return shift ? QStringLiteral(">") : QStringLiteral("<");
    if (pos == QLatin1String("AB11")) return shift ? QStringLiteral("_") : QStringLiteral("\\");
    if (pos == QLatin1String("AE13")) return shift ? QStringLiteral("|") : QStringLiteral("\\");
    const UsKey *k = usKey(pos);
    return k ? QString(QChar(shift ? k->shift : k->base)) : QString();
}

QString positionForScanCode(quint32 code, ScanTable table) {
    if (table == ScanTable::Current) {
#if defined(Q_OS_WIN)
        table = ScanTable::Windows;
#elif defined(Q_OS_MACOS)
        table = ScanTable::MacOS;
#else
        table = ScanTable::Linux;
#endif
    }
    static const QVector<QStringList> ansi = rows(Geometry::Ansi);
    const auto inRow = [](const QStringList &row, quint32 code, quint32 first, int skip) {
        // Row positions in order, from code `first`; `skip` leading entries not covered.
        const int i = int(code - first) + skip;
        return (code >= first && i < row.size()) ? row.at(i) : QString();
    };
    switch (table) {
    case ScanTable::Linux: {
        // X11 / Wayland keycodes: evdev + 8.
        if (code >= 10 && code <= 21) return inRow(ansi[0], code, 10, 1);
        if (code >= 24 && code <= 35) return inRow(ansi[1], code, 24, 0);
        if (code >= 38 && code <= 48) return inRow(ansi[2], code, 38, 0);
        if (code >= 52 && code <= 61) return inRow(ansi[3], code, 52, 0);
        switch (code) {
        case 49: return QStringLiteral("TLDE");
        case 51: return QStringLiteral("BKSL");
        case 94: return QStringLiteral("LSGT");
        case 97: return QStringLiteral("AB11");
        case 132: return QStringLiteral("AE13");
        default: return QString();
        }
    }
    case ScanTable::Windows: {
        // Set-1 make codes.
        if (code >= 0x02 && code <= 0x0D) return inRow(ansi[0], code, 0x02, 1);
        if (code >= 0x10 && code <= 0x1B) return inRow(ansi[1], code, 0x10, 0);
        if (code >= 0x1E && code <= 0x28) return inRow(ansi[2], code, 0x1E, 0);
        if (code >= 0x2C && code <= 0x35) return inRow(ansi[3], code, 0x2C, 0);
        switch (code) {
        case 0x29: return QStringLiteral("TLDE");
        case 0x2B: return QStringLiteral("BKSL");
        case 0x56: return QStringLiteral("LSGT");
        case 0x73: return QStringLiteral("AB11");
        case 0x7D: return QStringLiteral("AE13");
        default: return QString();
        }
    }
    case ScanTable::MacOS: {
        // Carbon kVK_* virtual keycodes (HIToolbox/Events.h).
        static const QHash<quint32, QString> mac = {
            {0x00, "AC01"}, {0x01, "AC02"}, {0x02, "AC03"}, {0x03, "AC04"}, {0x04, "AC06"},
            {0x05, "AC05"}, {0x06, "AB01"}, {0x07, "AB02"}, {0x08, "AB03"}, {0x09, "AB04"},
            {0x0A, "LSGT"}, {0x0B, "AB05"}, {0x0C, "AD01"}, {0x0D, "AD02"}, {0x0E, "AD03"},
            {0x0F, "AD04"}, {0x10, "AD06"}, {0x11, "AD05"}, {0x12, "AE01"}, {0x13, "AE02"},
            {0x14, "AE03"}, {0x15, "AE04"}, {0x16, "AE06"}, {0x17, "AE05"}, {0x18, "AE12"},
            {0x19, "AE09"}, {0x1A, "AE07"}, {0x1B, "AE11"}, {0x1C, "AE08"}, {0x1D, "AE10"},
            {0x1E, "AD12"}, {0x1F, "AD09"}, {0x20, "AD07"}, {0x21, "AD11"}, {0x22, "AD08"},
            {0x23, "AD10"}, {0x25, "AC09"}, {0x26, "AC07"}, {0x27, "AC11"}, {0x28, "AC08"},
            {0x29, "AC10"}, {0x2A, "BKSL"}, {0x2B, "AB08"}, {0x2C, "AB10"}, {0x2D, "AB06"},
            {0x2E, "AB07"}, {0x2F, "AB09"}, {0x32, "TLDE"}, {0x5D, "AE13"}, {0x5E, "AB11"}};
        return mac.value(code);
    }
    case ScanTable::Current:
        break;
    }
    return QString();
}

QString positionForKeyEvent(quint32 nativeScanCode, quint32 nativeVirtualKey, int qtKey,
                            ScanTable table) {
    if (nativeScanCode == 0) return positionForQtKey(qtKey);
#ifdef Q_OS_MACOS
    if (table == ScanTable::Current) table = ScanTable::MacOS;
#endif
    // kVK_ANSI_A is 0, so the virtual keycode is read whatever its value.
    return table == ScanTable::MacOS ? positionForScanCode(nativeVirtualKey, table)
                                     : positionForScanCode(nativeScanCode, table);
}

QString positionForQtKey(int key) {
    if (key >= Qt::Key_A && key <= Qt::Key_Z) {
        const char c = char('a' + (key - Qt::Key_A));
        for (const UsKey &k : kUs)
            if (k.base == c) return QLatin1String(k.pos);
    }
    if (key < 0x20 || key > 0x7E) return QString();
    for (const UsKey &k : kUs)
        if (int(k.base) == key || int(k.shift) == key) return QLatin1String(k.pos);
    return QString();
}

// ── Engine ──────────────────────────────────────────────────────────────────

ushort combiningFor(const QString &accent) {
    static const QHash<QString, ushort> m = {
        {QStringLiteral("´"), 0x0301}, {QStringLiteral("`"), 0x0300}, {QStringLiteral("^"), 0x0302},
        {QStringLiteral("~"), 0x0303}, {QStringLiteral("¨"), 0x0308}, {QStringLiteral("¸"), 0x0327},
        {QStringLiteral("°"), 0x030A}, {QStringLiteral("¯"), 0x0304}, {QStringLiteral("ˇ"), 0x030C},
        {QStringLiteral("˘"), 0x0306}, {QStringLiteral("˙"), 0x0307}, {QStringLiteral("˝"), 0x030B},
        {QStringLiteral("˛"), 0x0328}};
    return m.value(accent, 0);
}

void Engine::setLayout(const Layout *l) {
    m_layout = l;
    m_dead.clear();
}

QString Engine::digits(const QString &s) const {
    if (!m_layout || !m_layout->nativeDigits || !m_asciiDigits) return s;
    QString out = s;
    for (QChar &c : out)
        if (c.unicode() >= 0x0966 && c.unicode() <= 0x096F)
            c = QChar(ushort('0' + (c.unicode() - 0x0966)));
    return out;
}

QString Engine::combineDead(const QString &dead, const QString &text) const {
    const ushort mark = combiningFor(dead);
    if (mark && !text.isEmpty()) {
        const QString base = text.left(text.at(0).isHighSurrogate() ? 2 : 1);
        const QString composed = (base + QChar(mark)).normalized(QString::NormalizationForm_C);
        if (composed.size() == base.size()) return composed + text.mid(base.size());
    }
    return dead + text;
}

Action Engine::press(const QString &pos, bool shift, bool altgr) {
    Action a;
    if (!m_layout) return a;
    if (!m_layout->compose.isEmpty() && !altgr) {
        a.type = Action::Compose;
        a.text = usChar(pos, shift);
        if (a.text.isEmpty()) a.type = Action::None;
        return a;
    }
    const KeyOut o = m_layout->out(pos, shift, altgr);
    if (o.isEmpty()) return a;
    switch (o.kind) {
    case KeyOut::Dead:
        if (m_dead.isEmpty()) {
            m_dead = o.text;
            return a;
        }
        a.type = Action::Commit;
        a.text = m_dead;
        m_dead = m_dead == o.text ? QString() : o.text;
        return a;
    case KeyOut::Voice:
        a.type = Action::Voice;
        a.text = o.text;
        m_dead.clear();
        return a;
    case KeyOut::Tone:
        a.type = Action::Tone;
        a.text = o.text;
        return a;
    case KeyOut::Text:
        break;
    }
    a.type = Action::Commit;
    a.text = digits(o.text);
    if (!m_dead.isEmpty()) {
        a.text = combineDead(m_dead, a.text);
        m_dead.clear();
    }
    return a;
}

Action Engine::quick(int index) {
    Action a;
    if (!m_layout || index < 0 || index >= m_layout->quick.size()) return a;
    const KeyOut &o = m_layout->quick.at(index);
    m_dead.clear();
    a.text = o.text;
    a.type = o.kind == KeyOut::Tone    ? Action::Tone
             : o.kind == KeyOut::Voice ? Action::Voice
                                       : Action::Commit;
    if (a.type == Action::Commit) a.text = digits(a.text);
    return a;
}

Action Engine::space() {
    Action a;
    a.type = Action::Commit;
    a.text = m_dead.isEmpty() ? QStringLiteral(" ") : m_dead;
    m_dead.clear();
    return a;
}

QString Engine::label(const KeyOut &o) const {
    if (o.isEmpty()) return QString();
    if (o.kind == KeyOut::Tone) {
        static const char *const marks[] = {"ˉ", "ˊ", "ˇ", "ˋ", "·"};
        const int n = o.text.at(0).unicode() - '1';
        return QString::fromUtf8(marks[qBound(0, n, 4)]) + o.text;
    }
    if (o.kind != KeyOut::Text) return o.text;
    if (o.text == QStringLiteral("\u200D")) return QStringLiteral("ZWJ");
    if (o.text == QStringLiteral("\u200C")) return QStringLiteral("ZWNJ");
    const QString t = digits(o.text);
    // A lone mark gets a dotted circle; Indic shaping draws its own.
    const QChar::Category cat = t.at(0).category();
    const bool mark = cat == QChar::Mark_NonSpacing || cat == QChar::Mark_SpacingCombining ||
                      cat == QChar::Mark_Enclosing;
    const ushort c = t.at(0).unicode();
    const bool indic = c >= 0x0900 && c <= 0x0D7F;
    return mark && !indic ? QStringLiteral("\u25CC") + t : t;
}

}  // namespace Vk
