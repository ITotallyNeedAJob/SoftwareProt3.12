#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
class ExportPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit ExportPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~ExportPropertyManager();
};
