#pragma once
#include "qt_common.h"
#include "Dialog.h"
class QTreeView;
class QMenu;
class TemplatesWindow : public Dialog
{
    Q_OBJECT
public:
    explicit TemplatesWindow(QWidget *parent = Q_NULLPTR);
    virtual ~TemplatesWindow();
    void bindWidgets(QTreeView *tree, QMenu *menu);
    int currentIndexRow() const { return m_currentIndex; }
public slots:
    void helpClicked();
    void contextMenuRequested(const QPoint & p);
    void delClicked();
    void renameClicked();
    void templateIndexChanged();
private:
    QTreeView *m_tree;
    QMenu *m_menu;
    int m_currentIndex;
    bool m_renamed;
};
