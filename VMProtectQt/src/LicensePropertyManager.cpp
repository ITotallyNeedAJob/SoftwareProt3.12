#include "LicensePropertyManager.h"
LicensePropertyManager::LicensePropertyManager(QObject * parent)
    : PropertyManager(parent)
    , m_target(Q_NULLPTR)
    , m_readOnly(false)
{
}
LicensePropertyManager::~LicensePropertyManager()
{
}
void LicensePropertyManager::nameChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setName(value);
}
void LicensePropertyManager::emailChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setEmail(value);
}
void LicensePropertyManager::orderChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setOrder(value);
}
void LicensePropertyManager::dateChanged(const QDate & value)
{
    if (!m_target || m_readOnly)
        return;
    LicenseObject::Date d;
    d.year = static_cast<quint16>(value.year());
    d.month = static_cast<quint8>(value.month());
    d.day = static_cast<quint8>(value.day());
    m_target->setDate(d);
}
void LicensePropertyManager::commentsChanged(const QString & value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setComments(value);
}
void LicensePropertyManager::blockedChanged(bool value)
{
    if (!m_target || m_readOnly)
        return;
    m_target->setBlocked(value);
}
