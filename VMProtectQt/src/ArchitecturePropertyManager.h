#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
class ArchitecturePropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit ArchitecturePropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~ArchitecturePropertyManager();
};
