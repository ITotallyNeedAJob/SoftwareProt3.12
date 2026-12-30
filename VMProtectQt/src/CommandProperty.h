#pragma once
#include "qt_common.h"
#include "Property.h"
class CommandProperty : public Property
{
    Q_OBJECT
public:
    explicit CommandProperty(QObject *parent = Q_NULLPTR);
    virtual ~CommandProperty();
};
