#pragma once
#include "qt_common.h"
#include <QtCore/QDate>
#include <QtCore/QStringList>
class CoreObject
{
public:
    CoreObject()
        : m_flags(0), m_vmComplexity(0), m_vmVersion(0), m_vmInstances(0) {}
    quint32 flags() const { return m_flags; }
    void setFlag(quint32 mask, bool on)
    {
        if (on)
            m_flags |= mask;
        else
            m_flags &= ~mask;
    }
    void setWatermarkName(const QString &v) { m_watermarkName = v; }
    void setHWID(const QString &v) { m_hwid = v; }
    void setOutputFile(const QString &v) { m_outputFile = v; }
    void setVMSectionName(const QString &v) { m_vmSectionName = v; }
    void setMessage(int index, const QString &v)
    {
        if (index >= 0 && index < 5)
            m_messages[index] = v;
    }
    void setLicenseDataFileName(const QString &v) { m_licenseDataFileName = v; }
    void setActivationServer(const QString &v) { m_activationServer = v; }
    void setVmComplexity(quint8 v) { m_vmComplexity = v; }
    void setVmVersion(quint8 v) { m_vmVersion = v; }
    void setVmInstances(quint8 v) { m_vmInstances = v; }
    const QString &watermarkName() const { return m_watermarkName; }
    const QString &hwid() const { return m_hwid; }
    const QString &outputFile() const { return m_outputFile; }
    const QString &vmSectionName() const { return m_vmSectionName; }
    const QString &message(int index) const { return m_messages[index]; }
    const QString &licenseDataFileName() const { return m_licenseDataFileName; }
    const QString &activationServer() const { return m_activationServer; }
    quint8 vmComplexity() const { return m_vmComplexity; }
    quint8 vmVersion() const { return m_vmVersion; }
    quint8 vmInstances() const { return m_vmInstances; }
private:
    quint32 m_flags;
    QString m_watermarkName;
    QString m_hwid;
    QString m_outputFile;
    QString m_vmSectionName;
    QString m_messages[5];
    QString m_licenseDataFileName;
    QString m_activationServer;
    quint8 m_vmComplexity;
    quint8 m_vmVersion;
    quint8 m_vmInstances;
};
class LicenseObject
{
public:
    struct Date
    {
        quint16 year;
        quint8 month;
        quint8 day;
    };
    LicenseObject() : m_blocked(false) { m_date.year = 0; m_date.month = 0; m_date.day = 0; }
    void setName(const QString &v) { m_name = v; }
    void setEmail(const QString &v) { m_email = v; }
    void setOrder(const QString &v) { m_order = v; }
    void setDate(const Date &v) { m_date = v; }
    void setComments(const QString &v) { m_comments = v; }
    void setBlocked(bool v) { m_blocked = v; }
    const QString &name() const { return m_name; }
    const QString &email() const { return m_email; }
    const QString &order() const { return m_order; }
    const Date &date() const { return m_date; }
    const QString &comments() const { return m_comments; }
    bool blocked() const { return m_blocked; }
private:
    QString m_name;
    QString m_email;
    QString m_order;
    Date m_date;
    QString m_comments;
    bool m_blocked;
};
class WatermarkObject
{
public:
    WatermarkObject() : m_blocked(false) {}
    void setName(const QString &v) { m_name = v; }
    void setUnblocked(bool calleeArg) { m_blocked = !calleeArg; }
    const QString &name() const { return m_name; }
    bool blocked() const { return m_blocked; }
private:
    QString m_name;
    bool m_blocked;
};
class InternalFileObject
{
public:
    InternalFileObject() : m_action(0) {}
    void setName(const QString &v) { m_name = v; }
    void setFileName(const QString &v) { m_fileName = v; }
    void setAction(int v) { m_action = v; }
    const QString &name() const { return m_name; }
    const QString &fileName() const { return m_fileName; }
    int action() const { return m_action; }
private:
    QString m_name;
    QString m_fileName;
    int m_action;
};
class AssemblyObject
{
public:
    void setName(const QString &v) { m_name = v; }
    void setFileName(const QString &v) { m_fileName = v; }
    const QString &name() const { return m_name; }
    const QString &fileName() const { return m_fileName; }
private:
    QString m_name;
    QString m_fileName;
};
class FunctionObject
{
public:
    FunctionObject() : m_flags(0), m_compilationTypeEnabled(false), m_compilationType(0), m_complexity(0) {}
    quint32 flags() const { return m_flags; }
    void setFlags(quint32 v) { m_flags = v; }
    void setCompilationTypeEnabled(bool v) { m_compilationTypeEnabled = v; }
    void setCompilationType(quint8 v) { m_compilationType = v; }
    void setComplexity(int v) { m_complexity = v; }
    bool compilationTypeEnabled() const { return m_compilationTypeEnabled; }
    quint8 compilationType() const { return m_compilationType; }
    int complexity() const { return m_complexity; }
private:
    quint32 m_flags;
    bool m_compilationTypeEnabled;
    quint8 m_compilationType;
    int m_complexity;
};
class SegmentObject
{
public:
    SegmentObject() : m_excludedFromPacking(false), m_excludedFromMemoryProtection(false) {}
    void setExcludedFromPacking(bool v) { m_excludedFromPacking = v; }
    void setExcludedFromMemoryProtection(bool v) { m_excludedFromMemoryProtection = v; }
    bool excludedFromPacking() const { return m_excludedFromPacking; }
    bool excludedFromMemoryProtection() const { return m_excludedFromMemoryProtection; }
private:
    bool m_excludedFromPacking;
    bool m_excludedFromMemoryProtection;
};
class ImportObject
{
public:
    ImportObject() : m_excludedFromProtection(false) {}
    void setExcludedFromProtection(bool v) { m_excludedFromProtection = v; }
    bool excludedFromProtection() const { return m_excludedFromProtection; }
private:
    bool m_excludedFromProtection;
};
class ResourceObject
{
public:
    ResourceObject() : m_excludedFromPacking(false) {}
    void setExcludedFromPacking(bool v) { m_excludedFromPacking = v; }
    bool excludedFromPacking() const { return m_excludedFromPacking; }
private:
    bool m_excludedFromPacking;
};
class VmpSettings
{
public:
    static VmpSettings &instance()
    {
        static VmpSettings settings;
        return settings;
    }
    void setTheme(int v) { m_theme = v; }
    int theme() const { return m_theme; }
    void setLanguage(const QString &lang) { m_language = lang; }
    const QString &language() const { return m_language; }
    void setOption(bool v) { m_option = v; }
    bool option() const { return m_option; }
    QStringList &languages() { return m_languages; }
    bool systemDark() const { return m_systemDark; }
    void setSystemDark(bool v) { m_systemDark = v; }
private:
    VmpSettings() : m_theme(1), m_option(false), m_systemDark(false) {}
    int m_theme;
    bool m_option;
    bool m_systemDark;
    QString m_language;
    QStringList m_languages;
};
