#pragma once
#include "qt_common.h"
class Property;
class PropertyManager : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit PropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~PropertyManager();
    void setPropertyRows(QVector<Property *> *rows) { m_rows = rows; }
    QModelIndex indexForProperty(Property *prop) const;
public slots:
    void slotPropertyChanged(Property* prop);
    void slotPropertyDestroyed(Property* prop);
private:
    QVector<Property *> *m_rows;
};
