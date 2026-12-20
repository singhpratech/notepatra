// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef DBTREE_H
#define DBTREE_H

#include <QDialog>
#include <QHash>
#include <QPair>
#include <QString>
#include <QVector>

class QTreeWidget;
class QTreeWidgetItem;

namespace DbConnections { struct Record; }
namespace DuckDb { class Client; }

// v0.1.133 — the schema browser's introspection as a function (the MCP
// describe_table tool reads it). primaryKey is known only where the catalog
// query the browser already runs reports it (SQLite).
namespace DbSchema {
struct Column {
    QString name;
    QString type;
    bool primaryKey = false;
};
struct Table {
    QString schema;
    QString name;
    QString type;
    QVector<Column> columns;
    bool keysKnown = false;
};
QVector<Table> introspect(const DbConnections::Record &r, QString *outError);
#ifdef NOTEPATRA_HAVE_DUCKDB
// The DuckDB instance introspect() reads a DuckDB-backed record through: a
// .duckdb file is opened with external access and extension auto-install /
// auto-load off from the start; a CSV / Parquet / JSON record registers its
// view, then external access is turned off. False (and *outError) on failure.
bool openDuckDbForIntrospection(const DbConnections::Record &r, DuckDb::Client &c,
                                QString *outError);
#endif
// The tree's clipboard snippet: SELECT * FROM schema.name [LIMIT n], each part
// quoted for the engine (`driver`: a Record driver name); limit 0 = none.
QString selectSnippet(const QString &driver, const QString &schema, const QString &name, int limit);
// The "Send schema to AI" text, names quoted the same way.
QString schemaText(const QString &connection, const QString &driver, const QString &schema,
                   const QString &name, const QVector<QPair<QString, QString>> &columns);
} // namespace DbSchema
class QPushButton;
class QLineEdit;
class QLabel;
class QComboBox;

// v0.1.55 — Database Tree dialog. Opens from the AI panel's Data mode and
// surfaces every saved DB connection in a tree:
//
//   ▾ prod-postgres            [QPSQL]
//      ▸ public                (8 tables)
//          customers           (12 cols)
//          orders              (18 cols)
//      ▸ analytics             (1 table)
//   ▾ ./local.duckdb           [DUCKDB]
//          customers           ▼
//              id              INTEGER NOT NULL
//              name            VARCHAR
//              signed_up       TIMESTAMP
//
// Schema is introspected lazily — clicking a connection runs the schema
// query (INFORMATION_SCHEMA for SQL drivers, listTables/describeTable
// for DuckDB) and caches the result for the dialog's lifetime.
//
// Right-click on a table:
//   * "Sample 10 rows"      — runs SELECT * LIMIT 10, shows result inline
//   * "Send schema to AI"   — emits schemaForAi(blob); AIPanel pins it in
//                             the next outgoing prompt
//   * "Copy SELECT *"       — clipboard
class DbTreeDialog : public QDialog {
    Q_OBJECT
public:
    explicit DbTreeDialog(QWidget *parent = nullptr);

signals:
    // The user picked "Send schema to AI" on a table. The blob includes
    // the connection name + table qualified name + columns + types so the
    // model can answer questions about it without further tool calls.
    void schemaForAi(const QString &blob);

private slots:
    void onConnectionChanged();
    void onItemClicked(QTreeWidgetItem *item, int col);
    void onRefresh();
    void onContextMenu(const QPoint &pos);

private:
    void rebuildTree();
    void introspectAndExpand(QTreeWidgetItem *connItem);

    QComboBox *m_connCombo = nullptr;
    QPushButton *m_refreshBtn = nullptr;
    QLineEdit *m_filter = nullptr;
    QLabel *m_status = nullptr;
    QTreeWidget *m_tree = nullptr;
    // Cache of which connection has had its schema introspected this session.
    // Key: connection name. Value: true if loaded.
    QHash<QString, bool> m_introspected;
};

#endif
