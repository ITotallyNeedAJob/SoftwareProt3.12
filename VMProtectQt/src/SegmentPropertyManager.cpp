#include "SegmentPropertyManager.h"
SegmentPropertyManager::SegmentPropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
{
}
SegmentPropertyManager::~SegmentPropertyManager()
{
}
void SegmentPropertyManager::excludedFromPackingChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setExcludedFromPacking(value);
}
void SegmentPropertyManager::excludedFromMemoryProtectionChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setExcludedFromMemoryProtection(value);
}
