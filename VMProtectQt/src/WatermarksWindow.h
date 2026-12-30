#pragma once
#include "qt_common.h"
#include "Dialog.h"
#include <QtCore/QVector>
class QListWidget;
class QListWidgetItem;
class QLineEdit;
class QLabel;
class QPushButton;
class QCompleter;
class WatermarksWindow : public Dialog
{
    Q_OBJECT
public:
    explicit WatermarksWindow(QWidget *parent = Q_NULLPTR);
    virtual ~WatermarksWindow();
    int watermarkCount() const { return m_nodes.size(); }
    QString currentName() const;
    int scanCount() const { return m_scanCount; }
    QString statusText() const;
    void bindWidgets(QListWidget *list, QLineEdit *searchEdit, QLineEdit *fileEdit,
                     QLineEdit *processEdit, QLabel *statusLabel);
public slots:
    void addClicked();
    void delClicked();
    void renameClicked();
    void blockClicked();
    void watermarkSearchChanged();
    void watermarkIndexChanged();
    void itemDoubleClicked(const QModelIndex & index);
    void okButtonClicked();
    void scanButtonClicked();
    void watermarkNodeUpdated(ProjectNode* node);
    void watermarkNodeRemoved(ProjectNode* node);
    void fileButtonClicked();
    void processButtonClicked();
    void processEditDropDown();
    void processEditChanged();
    void contextMenuRequested(const QPoint & p);
    void helpClicked();
protected:
    virtual ProjectNode *currentWatermark() const;
private:
    void refreshItem(QListWidgetItem *item, ProjectNode *node);
    void rebuildCompleter();
    QListWidget *m_list;
    QLineEdit *m_searchEdit;
    QLineEdit *m_fileEdit;
    QLineEdit *m_processEdit;
    QLabel *m_statusLabel;
    QPushButton *m_processButton;
    QPushButton *m_scanButton;
    QCompleter *m_completer;
    QVector<ProjectNode *> m_nodes;
    int m_currentIndex;
    int m_serial;
    int m_scanCount;
};
