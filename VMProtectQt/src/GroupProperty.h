#pragma once
#include "qt_common.h"
#include "Property.h"
class GroupProperty : public Property
{
    Q_OBJECT
public:
    explicit GroupProperty(QObject *parent = Q_NULLPTR);
    virtual ~GroupProperty();
};
