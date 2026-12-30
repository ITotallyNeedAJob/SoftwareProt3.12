#include "TreePropertyEditor.h"
TreePropertyEditor::TreePropertyEditor(QWidget * parent)
    : QTreeView(parent)
{
}
TreePropertyEditor::~TreePropertyEditor()
{
}
void TreePropertyEditor::dataChanged(const QModelIndex & topLeft, const QModelIndex & bottomRight, const QVector<int> & roles)
{
    if (!topLeft.isValid())
        return;
    if (roles.isEmpty() || roles.contains(Qt::DisplayRole) || roles.contains(Qt::EditRole)) {
        if (viewport())
            viewport()->update();
        scrollTo(topLeft);
        if (bottomRight.isValid())
            scrollTo(bottomRight);
    }
}
void TreePropertyEditor::dataChanged(const QModelIndex & topLeft, const QModelIndex & bottomRight)
{
    QVector<int> roles;
    roles << Qt::DisplayRole << Qt::EditRole;
    dataChanged(topLeft, bottomRight, roles);
}
