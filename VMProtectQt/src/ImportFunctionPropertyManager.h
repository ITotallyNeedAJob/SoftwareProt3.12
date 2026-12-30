#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
class ImportFunctionPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit ImportFunctionPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~ImportFunctionPropertyManager();
};
