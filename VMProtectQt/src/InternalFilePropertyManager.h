#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
class InternalFilePropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit InternalFilePropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~InternalFilePropertyManager();
public:
    void attachTarget(InternalFileObject *target) { m_target = target; }
public slots:
    void nameChanged(const QString & value);
    void fileNameChanged(const QString & value);
    void actionChanged(int value);
private:
    InternalFileObject *m_target;
    bool m_readOnly;
};
