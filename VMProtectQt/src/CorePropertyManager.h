#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
#include "vmp_core_targets.h"
class BoolProperty;
class CorePropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit CorePropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~CorePropertyManager();
    void attachTarget(CoreObject *target, BoolProperty *vmVersionProperty = Q_NULLPTR);
public slots:
    void memoryProtectionChanged(bool value);
    void importProtectionChanged(bool value);
    void resourceProtectionChanged(bool value);
    void packOutputFileChanged(bool value);
    void cetCompatibleChanged(bool value);
    void watermarkNameChanged(const QString & value);
    void hwidChanged(const QString & value);
    void outputFileChanged(const QString & value);
    void detectionDebuggerChanged(int value);
    void detectioncpVMToolsChanged(bool value);
    void vmSectionNameChanged(const QString & value);
    void stripDebugInfoChanged(bool value);
    void stripRelocationsChanged(bool value);
    void messageDebuggerFoundChanged(const QString & value);
    void messageVMToolsFoundChanged(const QString & value);
    void messageFileCorruptedChanged(const QString & value);
    void messageSerialNumberRequiredChanged(const QString & value);
    void messageHWIDMismatchedChanged(const QString & value);
    void licenseDataFileNameChanged(const QString & value);
    void activationServerChanged(const QString & value);
    void vmComplexityChanged(int value);
    void vmVersionChanged(int value);
    void vmInstancesChanged(int value);
private:
    CoreObject *m_target;
    bool m_readOnly;
    BoolProperty *m_vmVersionProperty;
};
