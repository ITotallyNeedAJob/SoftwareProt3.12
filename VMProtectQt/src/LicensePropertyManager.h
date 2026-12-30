#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
#include <QtCore/QDate>
class LicensePropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit LicensePropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~LicensePropertyManager();
public:
    void attachTarget(LicenseObject *target) { m_target = target; }
public slots:
    void nameChanged(const QString & value);
    void emailChanged(const QString & value);
    void orderChanged(const QString & value);
    void dateChanged(const QDate & value);
    void commentsChanged(const QString & value);
    void blockedChanged(bool value);
private:
    LicenseObject *m_target;
    bool m_readOnly;
};
