#include "WatermarkPropertyManager.h"
WatermarkPropertyManager::WatermarkPropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
{
}
WatermarkPropertyManager::~WatermarkPropertyManager()
{
}
void WatermarkPropertyManager::nameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setName(value);
}
void WatermarkPropertyManager::blockedChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setUnblocked(value == 0);
}
