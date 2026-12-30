#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
class FunctionPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit FunctionPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~FunctionPropertyManager();
public:
    void attachTarget(FunctionObject *target) { m_target = target; }
public slots:
    void compilationTypeChanged(CompilationType value);
    void lockToKeyChanged(bool value);
    void complexityChanged(int value);
private:
    FunctionObject *m_target;
    bool m_readOnly;
};
