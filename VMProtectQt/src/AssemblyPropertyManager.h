#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
class AssemblyPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit AssemblyPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~AssemblyPropertyManager();
public:
    void attachTarget(AssemblyObject *target) { m_target = target; }
public slots:
    void nameChanged(const QString & value);
    void fileNameChanged(const QString & value);
private:
    AssemblyObject *m_target;
    bool m_readOnly;
};
