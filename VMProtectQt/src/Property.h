#pragma once
#include "qt_common.h"
class Property : public QObject
{
    Q_OBJECT
public:
    explicit Property(QObject *parent = Q_NULLPTR);
    virtual ~Property();
signals:
    void destroyed(Property* prop);
    void changed(Property* prop);
};
