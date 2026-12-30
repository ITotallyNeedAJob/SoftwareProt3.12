#include "ResourcePropertyManager.h"
ResourcePropertyManager::ResourcePropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
{
}
ResourcePropertyManager::~ResourcePropertyManager()
{
}
void ResourcePropertyManager::excludedFromPackingChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setExcludedFromPacking(value);
}
