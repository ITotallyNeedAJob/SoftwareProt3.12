#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
class ImportPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit ImportPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~ImportPropertyManager();
public:
    void attachTarget(ImportObject *target) { m_target = target; }
public slots:
    void excludedFromProtectionChanged(bool value);
private:
    ImportObject *m_target;
    bool m_readOnly;
};
