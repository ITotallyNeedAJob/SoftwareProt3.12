#include "CorePropertyManager.h"
#include "BoolProperty.h"
CorePropertyManager::CorePropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
    , m_vmVersionProperty(Q_NULLPTR)
{
}
CorePropertyManager::~CorePropertyManager()
{
}
void CorePropertyManager::attachTarget(CoreObject *target, BoolProperty *vmVersionProperty)
{
    m_target = target;
    m_vmVersionProperty = vmVersionProperty;
}
void CorePropertyManager::memoryProtectionChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFlag(4096, value);
}
void CorePropertyManager::importProtectionChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFlag(512, value);
}
void CorePropertyManager::resourceProtectionChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFlag(0x10000, value);
}
void CorePropertyManager::packOutputFileChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFlag(256, value);
}
void CorePropertyManager::cetCompatibleChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFlag(0x100000, value);
}
void CorePropertyManager::watermarkNameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setWatermarkName(value);
}
void CorePropertyManager::hwidChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setHWID(value);
}
void CorePropertyManager::outputFileChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setOutputFile(value);
}
void CorePropertyManager::detectionDebuggerChanged(int value)
{
    if (!m_target || m_readOnly)
        return;
    if (value != 0) {
        m_target->setFlag(1024, true);
        m_target->setFlag(0x20000, value == 2);
    } else {
        m_target->setFlag(1024, false);
        m_target->setFlag(0x20000, false);
    }
}
void CorePropertyManager::detectioncpVMToolsChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFlag(2048, value);
}
void CorePropertyManager::vmSectionNameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setVMSectionName(value);
}
void CorePropertyManager::stripDebugInfoChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFlag(0x40000, value);
}
void CorePropertyManager::stripRelocationsChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setFlag(0x8000, value);
}
void CorePropertyManager::messageDebuggerFoundChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setMessage(0, value);
}
void CorePropertyManager::messageVMToolsFoundChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setMessage(1, value);
}
void CorePropertyManager::messageFileCorruptedChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setMessage(2, value);
}
void CorePropertyManager::messageSerialNumberRequiredChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setMessage(3, value);
}
void CorePropertyManager::messageHWIDMismatchedChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setMessage(4, value);
}
void CorePropertyManager::licenseDataFileNameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setLicenseDataFileName(value);
}
void CorePropertyManager::activationServerChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setActivationServer(value);
}
void CorePropertyManager::vmComplexityChanged(int value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setVmComplexity(static_cast<quint8>(value));
}
void CorePropertyManager::vmVersionChanged(int value)
{
    if (!m_target || m_readOnly)
        return;
    const bool on = (value == 1);
    if (m_vmVersionProperty && m_vmVersionProperty->value() != on) {
        m_vmVersionProperty->m_value = on;
        emit m_vmVersionProperty->valueChanged(on);
        emit m_vmVersionProperty->changed(m_vmVersionProperty);
    }
    m_target->setVmVersion(static_cast<quint8>(value));
}
void CorePropertyManager::vmInstancesChanged(int value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setVmInstances(static_cast<quint8>(value));
}
