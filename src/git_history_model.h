// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NOTEPATRA_GIT_HISTORY_MODEL_H
#define NOTEPATRA_GIT_HISTORY_MODEL_H

// The Git tool's History list: a paged model over GitEngine::log() (pages
// load as the view scrolls, so a 50k-commit repository stays smooth), a
// lane graph built incrementally page by page, and the delegate that paints
// the graph and the branch/tag badges.
//
// Paging is driven by followView(), not by Qt's canFetchMore/fetchMore:
// QTreeView calls fetchMore on every relayout (QTreeViewPrivate::layout),
// and every page's rowsInserted relayouts, so with fetchMore on, a
// 50,500-commit history read itself to the end while nothing scrolled.

#include "git_engine.h"

#include <QAbstractTableModel>
#include <QColor>
#include <QHash>
#include <QList>
#include <QPointer>
#include <QStyledItemDelegate>
#include <QVector>

struct GitGraphLine {
    qint16 from = 0;
    qint16 to = 0;
    qint16 color = 0;
};

struct GitGraphRow {
    qint16 lane = 0;
    qint16 color = 0;
    QVector<GitGraphLine> up;   // top edge -> centre
    QVector<GitGraphLine> down; // centre -> bottom edge
    int width() const;          // lanes this row touches
};

// Assigns each commit (in topological order, newest first) a lane.
class GitLaneBuilder {
  public:
    GitGraphRow add(const QString &oid, const QStringList &parents);
    void reset();
    int maxLanes() const {
        return m_max;
    }

  private:
    int freeSlot();
    QVector<QString> m_lanes; // the commit each lane waits for
    QVector<qint16> m_colors;
    qint16 m_nextColor = 0;
    int m_max = 1;
};

class QAbstractItemView;

class GitHistoryModel : public QAbstractTableModel {
    Q_OBJECT
  public:
    enum Column { ColGraph, ColSubject, ColAuthor, ColDate, ColHash, ColCount };
    enum Role { OidRole = Qt::UserRole + 1, RefsRole, GraphRole, HeadRole, FullDateRole };

    explicit GitHistoryModel(QObject *parent = nullptr);

    void setEngine(GitEngine *engine);
    // false: only the current branch (Simple mode's timeline).
    void setAllRefs(bool all);
    void setPageSize(int n);
    // Drops what is loaded and loads it again: the first page, or at least
    // `atLeast` rows (the rows loaded before, so a place far down the list
    // can be found again), in pages of up to kRefillPage rows.
    void reload(int atLeast = 0);
    // A reload is still bringing back the rows it was asked for.
    bool isRefilling() const {
        return m_hasMore && m_refillTo > m_commits.size();
    }
    static constexpr int kRefillPage = 5000;
    // Loads the next page while fewer than a screenful of rows are left
    // below what `view` shows. Hidden views load nothing.
    void followView(QAbstractItemView *view);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation o, int role) const override;

    const GitCommitInfo &commitAt(int row) const {
        return m_commits.at(row);
    }
    const GitGraphRow &graphAt(int row) const {
        return m_graph.at(row);
    }
    int rowOf(const QString &oid) const {
        return m_rowOf.value(oid, -1);
    }
    bool isLoading() const {
        return m_loading;
    }
    bool hasMore() const {
        return m_hasMore;
    }
    int graphWidth() const;

  signals:
    void pageLoaded(int total);
    void loadFailed(const QString &error);

  protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

  private:
    void loadPage();
    void scheduleTopUp();
    void topUp();
    QPointer<GitEngine> m_engine;
    QList<QPointer<QAbstractItemView>> m_views;
    bool m_topUpQueued = false;
    QVector<GitCommitInfo> m_commits;
    QVector<GitGraphRow> m_graph;
    QHash<QString, int> m_rowOf;
    GitLaneBuilder m_lanes;
    bool m_allRefs = true;
    bool m_loading = false;
    bool m_hasMore = false;
    int m_pageSize = 400;
    int m_refillTo = 0;
    int m_generation = 0;
};

// Paints the lane graph (ColGraph) and ref badges before the subject.
class GitHistoryDelegate : public QStyledItemDelegate {
  public:
    explicit GitHistoryDelegate(QObject *parent = nullptr);
    void setColors(const QColor &text, const QColor &muted, const QColor &bg, bool dark);
    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;
    QSize sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;
    static QColor laneColor(int i);
    static constexpr int kLaneW = 14;

  private:
    QColor m_text, m_muted, m_bg;
    bool m_dark = true;
};

#endif
