#include "PropertyManager.h"
#include "Property.h"
PropertyManager::PropertyManager(QObject * parent)
    : QAbstractItemModel(parent)
    , m_rows(Q_NULLPTR)
{
}
PropertyManager::~PropertyManager()
{
}
QModelIndex PropertyManager::indexForProperty(Property *prop) const
{
    if (!prop)
        return QModelIndex();
    const int row = m_rows ? m_rows->indexOf(prop) : -1;
    if (row < 0)
        return QModelIndex();
    return createIndex(row, 0, prop);
}
void PropertyManager::slotPropertyChanged(Property* prop)
{
    const QModelIndex topLeft = indexForProperty(prop);
    QModelIndex bottomRight;
    if (topLeft.isValid()) {
        if (topLeft.column() == 1)
            bottomRight = topLeft;
        else
            bottomRight = index(topLeft.row(), 1, topLeft);
    }
    emit dataChanged(topLeft, bottomRight);
}
void PropertyManager::slotPropertyDestroyed(Property* prop)
{
    if (!prop || !m_rows)
        return;
    const int row = m_rows->indexOf(prop);
    if (row < 0)
        return;
    beginRemoveRows(QModelIndex(), row, row);
    m_rows->remove(row);
    endRemoveRows();
}
