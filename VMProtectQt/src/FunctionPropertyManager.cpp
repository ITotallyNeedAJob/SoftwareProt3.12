#include "FunctionPropertyManager.h"
FunctionPropertyManager::FunctionPropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
{
}
FunctionPropertyManager::~FunctionPropertyManager()
{
}
void FunctionPropertyManager::compilationTypeChanged(CompilationType value)
{
    if (!m_target || m_readOnly)
        return;
    const quint8 v = static_cast<quint8>(value);
    if (v == 0xff) {
        m_target->setCompilationTypeEnabled(false);
    } else {
        m_target->setCompilationTypeEnabled(true);
        m_target->setCompilationType(v);
    }
}
void FunctionPropertyManager::lockToKeyChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    quint32 flags = m_target->flags();
    if (value)
        flags |= (1u << 13);
    else
        flags &= ~(1u << 13);
    m_target->setFlags(flags);
}
void FunctionPropertyManager::complexityChanged(int value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setComplexity(value);
}
