// SPDX-License-Identifier: GPL-3.0-or-later
//
// View > Show Symbol, pinned against the ways it can rot.
//
// 1. THE RULES. The table is generated from Unicode's data by
//    scripts/gen_invisible_chars.py (test_invisible_chars_generated checks the
//    committed file against the data when the data is present). Here the
//    rules are checked on the table itself, against Qt's own Unicode
//    properties where Qt has them, so a wrong rule fails without the data.
//
// 2. SILENT NON-RENDERING. Every interesting failure in this feature is
//    invisible by construction: the representation round-trips through
//    SCI_GETREPRESENTATION perfectly while drawing nothing at all. So the
//    rendering assertions measure LAID-OUT PIXEL WIDTH via
//    SCI_POINTXFROMPOSITION. SCI_TEXTWIDTH is not usable: it measures raw
//    glyphs and ignores representations, so it reports 0 for a visible ZWSP.
//
// 3. THE SAVED CHOICE. The label setting moved from "npcDisplayMode" to
//    "symbolLabel"; a profile that only has the old key keeps its choice.

#include <QtTest>
#include <QApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <Qsci/qsciscintilla.h>

#include <QSet>

#include "config.h"
#include "editor_symbols.h"

using namespace EditorSymbols;

namespace {

QString hex(char32_t cp) {
    return QStringLiteral("U+%1").arg(uint(cp), 4, 16, QLatin1Char('0')).toUpper();
}

bool hasSet(char32_t cp, unsigned char set) {
    const Entry *e = find(cp);
    return e && (e->sets & set);
}

QString gcOf(const Entry &e) { return QString::fromLatin1(e.generalCategory); }

}  // namespace

class TestEditorSymbols : public QObject {
    Q_OBJECT

    QsciScintilla *m_sci = nullptr;

    // Width of the whole (single) line, in pixels, after forcing layout.
    long lineWidth() {
        QApplication::processEvents();
        const long len = m_sci->SendScintilla(QsciScintillaBase::SCI_GETLENGTH);
        return m_sci->SendScintilla(QsciScintillaBase::SCI_POINTXFROMPOSITION,
                                    (unsigned long)0, (long)len)
             - m_sci->SendScintilla(QsciScintillaBase::SCI_POINTXFROMPOSITION,
                                    (unsigned long)0, (long)0);
    }

    // Built via QChar rather than QString::fromUcs4, which swallows a lone
    // U+FEFF as a byte-order mark and would hand the editor "ab".
    static QString charFor(char32_t cp) {
        if (cp <= 0xFFFF) return QString(QChar(ushort(cp)));
        // Plane 14 holds the tag block and VS17..VS256. QChar(ushort) would
        // truncate them to an unrelated BMP character.
        const uint v = uint(cp) - 0x10000;
        return QString(QChar(ushort(0xD800 + (v >> 10))))
             + QChar(ushort(0xDC00 + (v & 0x3FF)));
    }

    // Width contributed by `cp` when sandwiched between two plain letters.
    long widthOf(char32_t cp) {
        m_sci->setText(QStringLiteral("ab"));
        forceRelayout(m_sci);
        const long without = lineWidth();

        m_sci->setText(QStringLiteral("a") + charFor(cp) + QStringLiteral("b"));
        forceRelayout(m_sci);
        return lineWidth() - without;
    }

    QString representation(char32_t cp) {
        const QByteArray key = utf8Of(cp);
        const long n = m_sci->SendScintilla(QsciScintillaBase::SCI_GETREPRESENTATION,
                                            (uintptr_t)key.constData(), (const char *)nullptr);
        QByteArray buf(int(n) + 1, '\0');
        m_sci->SendScintilla(QsciScintillaBase::SCI_GETREPRESENTATION,
                             (uintptr_t)key.constData(), buf.data());
        return QString::fromLatin1(buf.constData());
    }

private slots:

    void initTestCase() {
        m_sci = new QsciScintilla;
        m_sci->setUtf8(true);
        m_sci->resize(1200, 400);
        m_sci->show();
        QApplication::processEvents();
    }
    void cleanupTestCase() { delete m_sci; m_sci = nullptr; }

    void init() { apply(m_sci, NoSymbols); }

    // ── the measuring instrument itself ───────────────────────────────────
    //
    // Every negative assertion below ("width is 0") is worthless if the
    // measurement silently returns 0 for everything.
    void theWidthProbeCanActuallySeeCharacters() {
        QVERIFY2(widthOf(U'W') > 0, "the pixel probe reports 0 for a plain 'W' — "
                                    "every other assertion in this file is vacuous");
    }

    // ── the table's shape ─────────────────────────────────────────────────
    void theTableIsSortedUniqueAndEveryEntryIsInASet() {
        QVERIFY2(table().size() > 400, "the generated table is nearly empty");
        char32_t prev = 0;
        bool first = true;
        for (const Entry &e : table()) {
            QVERIFY2(first || e.codepoint > prev, qPrintable(hex(e.codepoint) + " out of order"));
            QVERIFY2(e.sets != 0, qPrintable(hex(e.codepoint) + " is in no set"));
            QVERIFY2(find(e.codepoint) && find(e.codepoint)->codepoint == e.codepoint,
                     qPrintable("find() misses " + hex(e.codepoint)));
            prev = e.codepoint;
            first = false;
        }
        QVERIFY(!find(U'a'));
    }

    // TAB/LF/CR/SPACE belong to Show Space and Tab and Show End of Line; a
    // representation here would hijack them and break both.
    void tabLineFeedCarriageReturnAndSpaceAreLeftToTheirOwnToggles() {
        for (char32_t cp : {U'\t', U'\n', U'\r', U' '})
            QVERIFY2(!find(cp), qPrintable(hex(cp) + " must not be in the table"));
    }

    // ── the set rules, checked against Qt's General_Category ──────────────
    //
    // Both directions: everything Qt calls Cc/Cf/Zs/Zl/Zp (bar the four left
    // to other toggles) is in the matching set, and every entry of a
    // category set is that category in Qt or unassigned in Qt's older Unicode.
    void theCategorySetsAreExactlyTheirGeneralCategories() {
        QStringList wrong;
        for (uint cp = 0; cp <= 0x10FFFF && wrong.size() < 20; ++cp) {
            if (cp == '\t' || cp == '\n' || cp == '\r' || cp == ' ') continue;
            unsigned char want = 0;
            switch (QChar::category(cp)) {
            case QChar::Other_Control:       want = SetControl; break;
            case QChar::Other_Format:        want = SetFormat; break;
            case QChar::Separator_Space:     want = SetSpace; break;
            case QChar::Separator_Line:
            case QChar::Separator_Paragraph: want = SetSeparator; break;
            default: break;
            }
            if (want && !hasSet(cp, want))
                wrong << hex(cp) + " is missing from its category set";
        }
        for (const Entry &e : table()) {
            const QChar::Category qt = QChar::category(uint(e.codepoint));
            const bool unassignedInQt = qt == QChar::Other_NotAssigned;
            auto expect = [&](unsigned char set, bool qtSays) {
                if (bool(e.sets & set) != qtSays && !(unassignedInQt && (e.sets & set)))
                    wrong << hex(e.codepoint) + " (" + gcOf(e) + ") set bit "
                             + QString::number(set) + " disagrees with Qt";
            };
            expect(SetControl, qt == QChar::Other_Control);
            expect(SetFormat, qt == QChar::Other_Format);
            expect(SetSpace, qt == QChar::Separator_Space);
            expect(SetSeparator,
                   qt == QChar::Separator_Line || qt == QChar::Separator_Paragraph);
        }
        QVERIFY2(wrong.isEmpty(), qPrintable(wrong.join("; ")));
    }

    // The stored category and the set bits tell the same story.
    void theStoredCategoryMatchesTheSetBits() {
        for (const Entry &e : table()) {
            const QString gc = gcOf(e);
            QCOMPARE(bool(e.sets & SetControl), gc == "Cc");
            QCOMPARE(bool(e.sets & SetFormat), gc == "Cf");
            QCOMPARE(bool(e.sets & SetSpace), gc == "Zs");
            QCOMPARE(bool(e.sets & SetSeparator), gc == "Zl" || gc == "Zp");
            QVERIFY2(gc != "Cn", qPrintable(hex(e.codepoint) + " is unassigned"));
            // Outside the primary set only the ignorable rule can put a code
            // point in the table.
            if (!(e.sets & kPrimarySets)) QVERIFY(e.sets & SetIgnorable);
        }
    }

    // Line_Break BK/CR/LF/NL minus the two Show End of Line draws.
    void theLineBreakSetIsTheMandatoryBreaksExceptCrAndLf() {
        QSet<char32_t> got;
        for (const Entry &e : table())
            if (e.sets & SetLineBreak) got.insert(e.codepoint);
        const QSet<char32_t> want{0x000B, 0x000C, 0x0085, 0x2028, 0x2029};
        QCOMPARE(got, want);
    }

    void aSampleOfEachCategoryLandsWhereTheRulesSay_data() {
        QTest::addColumn<uint>("cp");
        QTest::addColumn<int>("sets");
        // control
        QTest::newRow("NUL")  << 0x0000u << int(SetControl);
        QTest::newRow("BEL")  << 0x0007u << int(SetControl);
        QTest::newRow("ESC")  << 0x001Bu << int(SetControl);
        QTest::newRow("DEL")  << 0x007Fu << int(SetControl);
        QTest::newRow("C1 PAD") << 0x0080u << int(SetControl);
        QTest::newRow("C1 CSI") << 0x009Bu << int(SetControl);
        // line breaks (and their category)
        QTest::newRow("VT")  << 0x000Bu << int(SetControl | SetLineBreak);
        QTest::newRow("FF")  << 0x000Cu << int(SetControl | SetLineBreak);
        QTest::newRow("NEL") << 0x0085u << int(SetControl | SetLineBreak);
        QTest::newRow("LS")  << 0x2028u << int(SetSeparator | SetLineBreak);
        QTest::newRow("PS")  << 0x2029u << int(SetSeparator | SetLineBreak);
        // format, default-ignorable or not
        QTest::newRow("ZWSP") << 0x200Bu << int(SetFormat | SetIgnorable);
        QTest::newRow("RLO")  << 0x202Eu << int(SetFormat | SetIgnorable);
        QTest::newRow("BOM")  << 0xFEFFu << int(SetFormat | SetIgnorable);
        QTest::newRow("SHY")  << 0x00ADu << int(SetFormat | SetIgnorable);
        QTest::newRow("tag a") << 0xE0061u << int(SetFormat | SetIgnorable);
        QTest::newRow("language tag") << 0xE0001u << int(SetFormat | SetIgnorable);
        QTest::newRow("Arabic number sign") << 0x0600u << int(SetFormat);
        QTest::newRow("annotation anchor")  << 0xFFF9u << int(SetFormat);
        // spaces
        QTest::newRow("NBSP")  << 0x00A0u << int(SetSpace);
        QTest::newRow("EN SPACE") << 0x2002u << int(SetSpace);
        QTest::newRow("IDEOGRAPHIC") << 0x3000u << int(SetSpace);
        QTest::newRow("OGHAM") << 0x1680u << int(SetSpace);
        // default-ignorable only
        QTest::newRow("VS1")   << 0xFE00u << int(SetIgnorable);
        QTest::newRow("VS16")  << 0xFE0Fu << int(SetIgnorable);
        QTest::newRow("VS17")  << 0xE0100u << int(SetIgnorable);
        QTest::newRow("VS256") << 0xE01EFu << int(SetIgnorable);
        QTest::newRow("FVS4")  << 0x180Fu << int(SetIgnorable);
        QTest::newRow("CGJ")   << 0x034Fu << int(SetIgnorable);
        QTest::newRow("Hangul filler") << 0x3164u << int(SetIgnorable);
        QTest::newRow("Hangul choseong") << 0x115Fu << int(SetIgnorable);
        QTest::newRow("halfwidth filler") << 0xFFA0u << int(SetIgnorable);
        QTest::newRow("Khmer AQ") << 0x17B4u << int(SetIgnorable);
    }
    void aSampleOfEachCategoryLandsWhereTheRulesSay() {
        QFETCH(uint, cp);
        QFETCH(int, sets);
        const Entry *e = find(cp);
        QVERIFY2(e, qPrintable(hex(cp) + " is missing"));
        QCOMPARE(int(e->sets), sets);
    }

    // Unassigned default-ignorables are left out, and so is anything no rule
    // names (Braille blank is a visible-width blank glyph, not an invisible).
    void unassignedAndUnlistedCodePointsAreNotInTheTable_data() {
        QTest::addColumn<uint>("cp");
        QTest::newRow("reserved U+2065") << 0x2065u;
        QTest::newRow("reserved U+FFF0") << 0xFFF0u;
        QTest::newRow("reserved U+E0000") << 0xE0000u;
        QTest::newRow("reserved U+E0002") << 0xE0002u;
        QTest::newRow("reserved U+E0080") << 0xE0080u;
        QTest::newRow("reserved U+E01F0") << 0xE01F0u;
        QTest::newRow("Braille blank") << 0x2800u;
        QTest::newRow("letter") << uint('a');
        QTest::newRow("CJK") << 0x4E00u;
    }
    void unassignedAndUnlistedCodePointsAreNotInTheTable() {
        QFETCH(uint, cp);
        QVERIFY2(!find(cp), qPrintable(hex(cp) + " should not be in the table"));
    }

    // ── the label rules ───────────────────────────────────────────────────
    void shortNamesFollowTheLabelRules_data() {
        QTest::addColumn<uint>("cp");
        QTest::addColumn<int>("rule");
        QTest::addColumn<QString>("label");
        // 1. alias: the FIRST abbreviation listed
        QTest::newRow("ZWSP")  << 0x200Bu << int(RuleAlias) << "ZWSP";
        QTest::newRow("NBSP")  << 0x00A0u << int(RuleAlias) << "NBSP";
        QTest::newRow("LRM")   << 0x200Eu << int(RuleAlias) << "LRM";
        QTest::newRow("BOM")   << 0xFEFFu << int(RuleAlias) << "BOM";   // listed before ZWNBSP
        QTest::newRow("EOM")   << 0x0019u << int(RuleAlias) << "EOM";   // listed before EM
        QTest::newRow("SGC")   << 0x0099u << int(RuleAlias) << "SGC";
        QTest::newRow("NEL")   << 0x0085u << int(RuleAlias) << "NEL";
        QTest::newRow("DEL")   << 0x007Fu << int(RuleAlias) << "DEL";
        QTest::newRow("NNBSP") << 0x202Fu << int(RuleAlias) << "NNBSP";
        QTest::newRow("VS16")  << 0xFE0Fu << int(RuleAlias) << "VS16";
        QTest::newRow("VS17")  << 0xE0100u << int(RuleAlias) << "VS17";
        QTest::newRow("VS256") << 0xE01EFu << int(RuleAlias) << "VS256";
        QTest::newRow("CGJ")   << 0x034Fu << int(RuleAlias) << "CGJ";
        // 2. tag: "T" + the ASCII it mirrors
        QTest::newRow("tag a")     << 0xE0061u << int(RuleTag) << "Ta";
        QTest::newRow("tag A")     << 0xE0041u << int(RuleTag) << "TA";
        QTest::newRow("tag 0")     << 0xE0030u << int(RuleTag) << "T0";
        QTest::newRow("tag space") << 0xE0020u << int(RuleTag) << "T ";
        QTest::newRow("tag tilde") << 0xE007Eu << int(RuleTag) << "T~";
        // 3. initials: two-letter words whole, SPACE is SP
        QTest::newRow("LINE SEPARATOR")      << 0x2028u << int(RuleInitials) << "LS";
        QTest::newRow("PARAGRAPH SEPARATOR") << 0x2029u << int(RuleInitials) << "PS";
        QTest::newRow("EN SPACE")            << 0x2002u << int(RuleInitials) << "ENSP";
        QTest::newRow("THIN SPACE")          << 0x2009u << int(RuleInitials) << "TSP";
        QTest::newRow("THREE-PER-EM SPACE")  << 0x2004u << int(RuleInitials) << "TPEMSP";
        QTest::newRow("OGHAM SPACE MARK")    << 0x1680u << int(RuleInitials) << "OSPM";
        QTest::newRow("HANGUL FILLER")       << 0x3164u << int(RuleInitials) << "HF";
        QTest::newRow("KHMER ... AQ")        << 0x17B4u << int(RuleInitials) << "KVIAQ";
        QTest::newRow("LANGUAGE TAG")        << 0xE0001u << int(RuleInitials) << "LT";
        QTest::newRow("CANCEL TAG")          << 0xE007Fu << int(RuleInitials) << "CT";
        // 4. code point: initials that clash or run past six letters
        QTest::newRow("EN QUAD, ENQ is U+0005's") << 0x2000u << int(RuleCodePoint) << "U+2000";
        QTest::newRow("ARABIC SIGN SANAH, clash") << 0x0601u << int(RuleCodePoint) << "U+0601";
        QTest::newRow("seven letters")            << 0x13432u << int(RuleCodePoint) << "U+13432";
    }
    void shortNamesFollowTheLabelRules() {
        QFETCH(uint, cp);
        QFETCH(int, rule);
        QFETCH(QString, label);
        const Entry *e = find(cp);
        QVERIFY2(e, qPrintable(hex(cp) + " is missing"));
        QCOMPARE(int(e->rule), rule);
        QCOMPARE(labelFor(*e, Label::ShortName), label);
    }

    // The rules hold for every entry, not just the sample.
    void everyShortNameObeysItsRuleAndIsUnique() {
        QHash<QString, char32_t> seen;
        for (const Entry &e : table()) {
            const QString s = labelFor(e, Label::ShortName);
            QVERIFY2(!s.isEmpty(), qPrintable(hex(e.codepoint) + " has no label"));
            for (QChar c : s)
                QVERIFY2(c.unicode() >= 0x20 && c.unicode() < 0x7F,
                         qPrintable(hex(e.codepoint) + " label is not printable ASCII"));
            QVERIFY2(!seen.contains(s), qPrintable(QStringLiteral("%1 and %2 both read \"%3\"")
                                                       .arg(hex(seen.value(s)), hex(e.codepoint), s)));
            seen.insert(s, e.codepoint);
            switch (e.rule) {
            case RuleTag:
                QVERIFY(e.codepoint >= 0xE0020 && e.codepoint <= 0xE007E);
                QCOMPARE(s, QStringLiteral("T") + QChar(char16_t(e.codepoint - 0xE0000)));
                break;
            case RuleInitials:
                QVERIFY2(s.size() >= 2 && s.size() <= 6, qPrintable(hex(e.codepoint) + " " + s));
                for (QChar c : s) QVERIFY(c.isUpper() || c.isDigit());
                break;
            case RuleCodePoint:
                QCOMPARE(s, labelFor(e, Label::CodePoint));
                break;
            case RuleAlias:
                QVERIFY2(!s.startsWith("U+"), qPrintable(hex(e.codepoint)));
                break;
            default:
                QFAIL(qPrintable(hex(e.codepoint) + " has an unknown label rule"));
            }
        }
    }

    void codePointLabelsAreUpperCaseAndAtLeastFourDigits() {
        QCOMPARE(labelFor(*find(0x00A0), Label::CodePoint), QStringLiteral("U+00A0"));
        QCOMPARE(labelFor(*find(0x0007), Label::CodePoint), QStringLiteral("U+0007"));
        QCOMPARE(labelFor(*find(0x200B), Label::CodePoint), QStringLiteral("U+200B"));
        QCOMPARE(labelFor(*find(0xE0061), Label::CodePoint), QStringLiteral("U+E0061"));
    }

    void utf8EncodingIsCorrect() {
        QCOMPARE(utf8Of(0x200B), QByteArray("\xE2\x80\x8B"));
        QCOMPARE(utf8Of(0x00A0), QByteArray("\xC2\xA0"));
        QCOMPARE(utf8Of(0xFEFF), QByteArray("\xEF\xBB\xBF"));
        QCOMPARE(utf8Of(0x07),   QByteArray("\x07"));
        QCOMPARE(utf8Of(0xE0061), QByteArray("\xF3\xA0\x81\xA1"));
    }

    // ── the toggles map onto the sets ─────────────────────────────────────
    void eachToggleDrawsItsSetsAndOnlyThem() {
        QCOMPARE(int(setsFor(NoSymbols)), 0);
        QCOMPARE(int(setsFor(ControlAndBreaks)), int(SetControl | SetSeparator | SetLineBreak));
        QCOMPARE(int(setsFor(FormatAndSpaces)), int(SetFormat | SetSpace));
        QCOMPARE(int(setsFor(Ignorable)), int(SetIgnorable));
        // Between them the two default-visible toggles draw the primary set.
        QCOMPARE(int(setsFor(Categories(ControlAndBreaks) | FormatAndSpaces) & kPrimarySets),
                 int(kPrimarySets));
    }

    // What Scintilla is told, for every entry, with each toggle alone.
    void everyEntryGetsItsLabelExactlyWhenOneOfItsTogglesIsOn() {
        for (Category c : {ControlAndBreaks, FormatAndSpaces, Ignorable}) {
            apply(m_sci, c);
            const unsigned char on = setsFor(c);
            for (const Entry &e : table()) {
                if (e.codepoint == 0) continue;  // unkeyable, see apply()
                const QString got = representation(e.codepoint);
                const QString want = (e.sets & on) ? labelFor(e, Label::ShortName) : QString();
                QVERIFY2(got == want, qPrintable(QStringLiteral("%1 with toggle %2: \"%3\", want \"%4\"")
                                                     .arg(hex(e.codepoint)).arg(int(c)).arg(got, want)));
            }
        }
    }

    // ── it really draws ───────────────────────────────────────────────────
    //
    // "there is symbol zwsp ... and my notepatra is not able to catch it"
    void zeroWidthSpaceIsInvisibleUntilTheFeatureIsOn() {
        apply(m_sci, NoSymbols);
        QCOMPARE(widthOf(0x200B), 0L);
        apply(m_sci, FormatAndSpaces);
        QVERIFY2(widthOf(0x200B) > 0, "U+200B still renders as nothing with its toggle on");
    }

    // Every entry, in pixels: on is wider than off. Compared against its own
    // off-state, not zero: a few are not zero-width (a Hangul filler is a
    // blank glyph with an advance, a prepended concatenation mark carries a
    // sign); what matters is that the toggle makes them visible.
    void everyEntryLaysOutWiderWithItsToggleOn() {
        QStringList invisible;
        for (const Entry &e : table()) {
            if (e.codepoint == 0) continue;
            apply(m_sci, NoSymbols);
            const long off = widthOf(e.codepoint);
            apply(m_sci, allCategories());
            const long on = widthOf(e.codepoint);
            if (on <= off)
                invisible << QStringLiteral("%1 (%2: %3px vs %4px)")
                                 .arg(hex(e.codepoint), labelFor(e, Label::ShortName))
                                 .arg(on).arg(off);
        }
        QVERIFY2(invisible.isEmpty(),
                 qPrintable(QStringLiteral("these draw no wider: ") + invisible.join(", ")));
    }

    // A code point in two sets is drawn while EITHER toggle is on.
    void aCodePointInTwoSetsIsDrawnByEitherToggle() {
        apply(m_sci, FormatAndSpaces);
        const long viaFormat = widthOf(0x200B);
        apply(m_sci, Ignorable);
        const long viaIgnorable = widthOf(0x200B);
        QVERIFY(viaFormat > 0);
        QCOMPARE(viaIgnorable, viaFormat);
        // ... and a code point in one set is left alone by the others.
        QCOMPARE(widthOf(0x00A0) > 0, true);        // NBSP's glyph has an advance
        apply(m_sci, Ignorable);
        const long nbspIgnorable = widthOf(0x00A0);
        apply(m_sci, NoSymbols);
        QCOMPARE(nbspIgnorable, widthOf(0x00A0));
        const long vs16Off = widthOf(0xFE0F);
        apply(m_sci, FormatAndSpaces);
        QCOMPARE(widthOf(0xFE0F), vs16Off);         // VS16 is not Cf
    }

    // The label setting has to reach Scintilla, not just labelFor(). "U+200B"
    // is longer than "ZWSP", so the blob must lay out wider.
    void codePointLabelsActuallyRenderWiderThanShortNames() {
        apply(m_sci, FormatAndSpaces, Label::ShortName);
        const long shortName = widthOf(0x200B);
        QVERIFY2(shortName > 0, "U+200B draws nothing with short names");
        apply(m_sci, FormatAndSpaces, Label::CodePoint);
        const long codePoint = widthOf(0x200B);
        QVERIFY2(codePoint > shortName,
                 qPrintable(QStringLiteral("code point labels laid out %1px vs %2px")
                                .arg(codePoint).arg(shortName)));
    }

    // ── the layout-cache trap ─────────────────────────────────────────────
    void togglingWorksOnADocumentThatIsAlreadyOpen() {
        apply(m_sci, NoSymbols);
        m_sci->setText(QStringLiteral("a") + charFor(0x200B) + QStringLiteral("b"));
        forceRelayout(m_sci);
        const long before = lineWidth();
        apply(m_sci, FormatAndSpaces);
        QVERIFY2(lineWidth() > before,
                 "turning the feature on did not affect a document that was already "
                 "laid out — the layout cache was not invalidated");
    }

    void turningItBackOffRestoresTheOriginalRendering() {
        apply(m_sci, FormatAndSpaces);
        QVERIFY(widthOf(0x200B) > 0);
        apply(m_sci, NoSymbols);
        QCOMPARE(widthOf(0x200B), 0L);
    }

    // SCI_CLEARREPRESENTATION reads its string from wParam; the natural
    // overload would segfault. Reaching the end IS the assertion.
    void clearingRepresentationsDoesNotCrash() {
        for (int i = 0; i < 3; ++i) {
            apply(m_sci, allCategories());
            apply(m_sci, NoSymbols);
        }
        QVERIFY(true);
    }

    void controlCharactersAreVisibleAndCanBeSuppressed() {
        apply(m_sci, ControlAndBreaks);
        const long on = widthOf(0x07);
        QVERIFY2(on > 0, "BEL draws nothing with the control toggle on");
        apply(m_sci, NoSymbols);
        QVERIFY2(widthOf(0x07) < on,
                 "turning control characters off did not shrink BEL — Scintilla's "
                 "built-in mnemonic was not overridden");
    }

    void theTogglesDoNotDisturbTabs() {
        m_sci->setWhitespaceVisibility(QsciScintilla::WsVisible);
        m_sci->setText(QStringLiteral("a\tb"));
        forceRelayout(m_sci);
        const long tabbed = lineWidth();
        apply(m_sci, allCategories());
        m_sci->setText(QStringLiteral("a\tb"));
        forceRelayout(m_sci);
        QCOMPARE(lineWidth(), tabbed);
        m_sci->setWhitespaceVisibility(QsciScintilla::WsInvisible);
    }

    // ── the saved label choice ────────────────────────────────────────────
    void theOldLabelKeyMapsToTheNewOne_data() {
        QTest::addColumn<QByteArray>("json");
        QTest::addColumn<QString>("label");
        QTest::newRow("old: code point")   << QByteArray(R"({"npcDisplayMode":1})") << "codepoint";
        QTest::newRow("old: abbreviation") << QByteArray(R"({"npcDisplayMode":0})") << "short";
        QTest::newRow("old: out of range") << QByteArray(R"({"npcDisplayMode":7})") << "short";
        QTest::newRow("neither key")       << QByteArray("{}") << "short";
        QTest::newRow("new: code point")   << QByteArray(R"({"symbolLabel":"codepoint"})") << "codepoint";
        QTest::newRow("new key wins")
            << QByteArray(R"({"symbolLabel":"short","npcDisplayMode":1})") << "short";
        QTest::newRow("new key garbage")   << QByteArray(R"({"symbolLabel":"huge"})") << "short";
    }
    void theOldLabelKeyMapsToTheNewOne() {
        QFETCH(QByteArray, json);
        QFETCH(QString, label);
        QCOMPARE(Config::symbolLabelFrom(QJsonDocument::fromJson(json).object()), label);
    }

    // End to end: a config.json written by an older build, loaded, saved,
    // and drawn.
    void anOldProfileKeepsItsCodePointChoiceThroughLoadSaveAndApply() {
        const QString path = Config::configPath();
        QVERIFY2(QDir::cleanPath(path).startsWith(QDir::cleanPath(qEnvironmentVariable("HOME"))),
                 qPrintable("refusing to touch a config outside the test's home: " + path));
        {
            QFile f(path);
            QVERIFY(f.open(QIODevice::WriteOnly | QIODevice::Truncate));
            f.write(R"({"npcDisplayMode":1,"showNonPrintingChars":true})");
        }
        Config &cfg = Config::instance();
        cfg.load();
        QCOMPARE(cfg.symbolLabel, QStringLiteral("codepoint"));
        cfg.save();
        QFile f(path);
        QVERIFY(f.open(QIODevice::ReadOnly));
        const QJsonObject o = QJsonDocument::fromJson(f.readAll()).object();
        QCOMPARE(o.value("symbolLabel").toString(), QStringLiteral("codepoint"));
        QVERIFY2(!o.contains("npcDisplayMode"), "the old key is still written");

        applyFromConfig(m_sci);
        QCOMPARE(representation(0x200B), QStringLiteral("U+200B"));
        cfg.symbolLabel = QString::fromLatin1(Config::kSymbolLabelShortName);
        applyFromConfig(m_sci);
        QCOMPARE(representation(0x200B), QStringLiteral("ZWSP"));
    }
};

int main(int argc, char **argv) {
    // Config lives under HOME / XDG_CONFIG_HOME / APPDATA: point all of them
    // at a throwaway folder before anything reads them.
    QTemporaryDir home;
    if (!home.isValid()) return 2;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", (home.path() + "/AppData/Roaming").toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    QApplication app(argc, argv);
    TestEditorSymbols t;
    return QTest::qExec(&t, argc, argv);
}

#include "test_editor_symbols.moc"
