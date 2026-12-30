#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
class WatermarkPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit WatermarkPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~WatermarkPropertyManager();
public:
    void attachTarget(WatermarkObject *target) { m_target = target; }
public slots:
    void nameChanged(const QString & value);
    void blockedChanged(bool value);
private:
    WatermarkObject *m_target;
    bool m_readOnly;
};
