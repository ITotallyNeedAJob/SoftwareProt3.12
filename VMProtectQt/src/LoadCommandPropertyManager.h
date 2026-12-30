#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
class LoadCommandPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit LoadCommandPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~LoadCommandPropertyManager();
};
