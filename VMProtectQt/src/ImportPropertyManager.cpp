#include "ImportPropertyManager.h"
ImportPropertyManager::ImportPropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
{
}
ImportPropertyManager::~ImportPropertyManager()
{
}
void ImportPropertyManager::excludedFromProtectionChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setExcludedFromProtection(value);
}
