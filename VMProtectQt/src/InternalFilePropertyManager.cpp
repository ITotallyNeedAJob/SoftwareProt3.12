#include "InternalFilePropertyManager.h"
InternalFilePropertyManager::InternalFilePropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
{
}
InternalFilePropertyManager::~InternalFilePropertyManager()
{
}
void InternalFilePropertyManager::nameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setName(value);
}
void InternalFilePropertyManager::fileNameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFileName(value);
}
void InternalFilePropertyManager::actionChanged(int value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setAction(value);
}
