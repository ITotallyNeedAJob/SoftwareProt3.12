#include "TemplatesWindow.h"
#include <QtWidgets/QTreeView>
#include <QtWidgets/QMenu>
#include <QtWidgets/QAbstractItemView>
TemplatesWindow::TemplatesWindow(QWidget * parent)
    : Dialog(parent)
    , m_tree(Q_NULLPTR)
    , m_menu(Q_NULLPTR)
    , m_currentIndex(-1)
    , m_renamed(false)
{
}
TemplatesWindow::~TemplatesWindow()
{
}
void TemplatesWindow::bindWidgets(QTreeView *tree, QMenu *menu)
{
    m_tree = tree;
    m_menu = menu;
    if (m_tree && m_tree->selectionModel()) {
        connect(m_tree->selectionModel(), SIGNAL(currentChanged(QModelIndex,QModelIndex)),
                this, SLOT(templateIndexChanged()));
    }
}
void TemplatesWindow::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
void TemplatesWindow::contextMenuRequested(const QPoint & p)
{
    if (!m_tree || !m_menu)
        return;
    const QPoint globalPos = m_tree->viewport()->mapToGlobal(p);
    m_menu->exec(globalPos, Q_NULLPTR);
}
void TemplatesWindow::delClicked()
{
    if (!m_tree || !m_tree->model())
        return;
    const QModelIndex current = m_tree->currentIndex();
    if (!current.isValid())
        return;
    const QModelIndex parent = current.parent();
    if (m_tree->model()->removeRow(current.row(), parent)) {
        m_currentIndex = -1;
        setWindowTitle(QStringLiteral("Templates"));
    }
}
void TemplatesWindow::renameClicked()
{
    if (!m_tree)
        return;
    m_renamed = true;
    m_tree->edit(m_tree->currentIndex());
}
void TemplatesWindow::templateIndexChanged()
{
    m_currentIndex = (m_tree && m_tree->currentIndex().isValid()) ? m_tree->currentIndex().row() : -1;
    if (m_tree && m_tree->currentIndex().isValid())
        setWindowTitle(QStringLiteral("Templates - %1").arg(m_tree->currentIndex().data().toString()));
    else
        setWindowTitle(QStringLiteral("Templates"));
}
