#include "AssemblyPropertyManager.h"
AssemblyPropertyManager::AssemblyPropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
{
}
AssemblyPropertyManager::~AssemblyPropertyManager()
{
}
void AssemblyPropertyManager::nameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setName(value);
}
void AssemblyPropertyManager::fileNameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFileName(value);
}
