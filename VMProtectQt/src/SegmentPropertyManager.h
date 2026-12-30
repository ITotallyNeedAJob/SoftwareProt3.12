#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
class SegmentPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit SegmentPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~SegmentPropertyManager();
public:
    void attachTarget(SegmentObject *target) { m_target = target; }
public slots:
    void excludedFromPackingChanged(bool value);
    void excludedFromMemoryProtectionChanged(bool value);
private:
    SegmentObject *m_target;
    bool m_readOnly;
};
