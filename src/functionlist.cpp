// SPDX-License-Identifier: GPL-3.0-or-later

#include "functionlist.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QRegularExpression>
#include "unicode_text.h"
#include <QTreeWidgetItem>

FunctionList::FunctionList(QWidget *parent) : QWidget(parent) {
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto *header = new QLabel(tr("  Function List"));
    header->setMinimumHeight(28);
    header->setStyleSheet("QLabel { font-weight: 600; padding: 4px 6px; }");
    layout->addWidget(header);

    m_tree = new QTreeWidget;
    m_tree->setHeaderHidden(true);
    m_tree->setRootIsDecorated(true);
    m_tree->setAnimated(true);
    layout->addWidget(m_tree);

    connect(m_tree, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem *item, int) {
        QVariant v = item->data(0, Qt::UserRole);
        if (v.isValid())
            emit navigateRequested(v.toInt());
    });
}

QVector<FunctionList::Symbol> FunctionList::parseSymbols(const QString &text,
                                                        const QString &language) {
    struct Pattern { QRegularExpression re; QString kind; };
    QVector<Pattern> patterns;

    if (language == "Python") {
        patterns.append({UnicodeText::unicodeRegex("^\\s*class\\s+(\\w+)"), "class"});
        patterns.append({UnicodeText::unicodeRegex("^\\s*(?:async\\s+)?def\\s+(\\w+)"), "function"});
    } else if (language == "JavaScript" || language == "TypeScript") {
        patterns.append({UnicodeText::unicodeRegex("^\\s*class\\s+(\\w+)"), "class"});
        patterns.append({UnicodeText::unicodeRegex("^\\s*(?:async\\s+)?function\\s+(\\w+)"), "function"});
        patterns.append({UnicodeText::unicodeRegex("^\\s*(?:const|let|var)\\s+(\\w+)\\s*=\\s*(?:async\\s+)?\\("), "function"});
    } else if (language == "C" || language == "C++" || language == "C#" || language == "Java") {
        patterns.append({UnicodeText::unicodeRegex("^\\s*(?:public|private|protected)?\\s*class\\s+(\\w+)"), "class"});
        patterns.append({UnicodeText::unicodeRegex("^\\s*(?:\\w+\\s+)+(\\w+)\\s*\\([^)]*\\)\\s*\\{"), "function"});
    } else {
        patterns.append({UnicodeText::unicodeRegex("^\\s*(?:class|struct|interface)\\s+(\\w+)"), "class"});
        patterns.append({UnicodeText::unicodeRegex("^\\s*(?:def|function|fn|func|sub)\\s+(\\w+)"), "function"});
    }

    QVector<Symbol> out;
    const QStringList lines = text.split('\n');
    for (int lineNum = 0; lineNum < lines.size(); lineNum++) {
        const QString &line = lines[lineNum];
        for (const auto &pat : patterns) {
            auto match = pat.re.match(line);
            if (match.hasMatch()) {
                out.append({match.captured(1), pat.kind, lineNum + 1});
                break;
            }
        }
    }
    return out;
}

void FunctionList::updateSymbols(const QString &text, const QString &language) {
    m_tree->clear();
    QTreeWidgetItem *classesNode = nullptr, *funcsNode = nullptr;
    for (const Symbol &sym : parseSymbols(text, language)) {
        QTreeWidgetItem *parent;
        if (sym.kind == "class") {
            if (!classesNode) {
                classesNode = new QTreeWidgetItem(m_tree, QStringList(tr("Classes")));
                classesNode->setExpanded(true);
                QFont bf = classesNode->font(0); bf.setBold(true); classesNode->setFont(0, bf);
            }
            parent = classesNode;
        } else {
            if (!funcsNode) {
                funcsNode = new QTreeWidgetItem(m_tree, QStringList(tr("Functions")));
                funcsNode->setExpanded(true);
                QFont bf = funcsNode->font(0); bf.setBold(true); funcsNode->setFont(0, bf);
            }
            parent = funcsNode;
        }
        auto *item = new QTreeWidgetItem(parent, QStringList(sym.name));
        item->setData(0, Qt::UserRole, sym.line);
    }
}
