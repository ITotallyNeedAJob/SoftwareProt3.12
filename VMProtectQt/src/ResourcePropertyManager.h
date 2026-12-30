#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
class ResourcePropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit ResourcePropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~ResourcePropertyManager();
public:
    void attachTarget(ResourceObject *target) { m_target = target; }
public slots:
    void excludedFromPackingChanged(bool value);
private:
    ResourceObject *m_target;
    bool m_readOnly;
};
