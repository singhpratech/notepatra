// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef TERMINAL_STREAM_H
#define TERMINAL_STREAM_H

#include <QByteArray>
#include <QString>
#include <QTextCodec>
#include <QTextDecoder>
#include <memory>

// Turns the byte chunks a QProcess hands out into text, one command at a
// time. A read can end in the middle of a UTF-8 character (a Hindi letter is
// three bytes) or in the middle of an ANSI escape sequence; decoding each
// chunk on its own turned the first into U+FFFD and dropped the second. The
// decoder keeps the unfinished bytes and the unfinished escape for the next
// chunk. reset() before each new command, finish() when the process ends.
class TerminalStreamDecoder {
public:
    TerminalStreamDecoder() { reset(); }

    void reset() {
        m_decoder.reset(QTextCodec::codecForName("UTF-8")->makeDecoder());
        m_carry.clear();
    }

    QString feed(const QByteArray &bytes) {
        QString text = m_carry + m_decoder->toUnicode(bytes);
        m_carry.clear();
        const int hold = incompleteEscapeStart(text);
        if (hold >= 0) {
            m_carry = text.mid(hold);
            text.truncate(hold);
        }
        return text;
    }

    // End of the stream: whatever was held back. Bytes of a character that
    // never completed become one U+FFFD, like any other invalid input.
    QString finish() {
        QString text = m_carry;
        m_carry.clear();
        if (m_decoder->needsMoreData()) text += QChar(QChar::ReplacementCharacter);
        reset();
        return text;
    }

private:
    // Start of an escape sequence that the text ends inside of, or -1. Only
    // ESC alone and ESC '[' params without the final byte are held (that
    // is what the ANSI parser reads); anything longer than kMaxHeld is let
    // through so a stray ESC cannot hide output forever.
    static int incompleteEscapeStart(const QString &text) {
        static const int kMaxHeld = 64;
        const int n = text.size();
        const int from = qMax(0, n - kMaxHeld);
        const int k = text.lastIndexOf(QChar(0x1B));
        if (k < from) return -1;
        if (k == n - 1) return k;
        if (text.at(k + 1) != QLatin1Char('[')) return -1;
        // ECMA-48 CSI: parameter bytes 0x30-0x3F, intermediate bytes
        // 0x20-0x2F, then ONE final byte 0x40-0x7E ('~' ends ESC[2~, not
        // only letters). Anything else means this is not a CSI being cut.
        for (int j = k + 2; j < n; ++j) {
            const ushort c = text.at(j).unicode();
            if (c >= 0x40 && c <= 0x7E) return -1;  // complete
            if (c < 0x20 || c > 0x3F) return -1;    // not a CSI
        }
        return k;
    }

    std::unique_ptr<QTextDecoder> m_decoder;
    QString m_carry;
};

#endif
