#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
class AddressCalculator : public PropertyManager
{
    Q_OBJECT
public:
    explicit AddressCalculator(QObject *parent = Q_NULLPTR);
    virtual ~AddressCalculator();
    quint64 address() const { return m_address; }
    quint64 offset() const { return m_offset; }
    int segment() const { return m_segment; }
    static bool parseNumber(const QString &text, quint64 &value);
public slots:
    void addressChanged(const QString & value);
    void offsetChanged(const QString & value);
    void segmentChanged(int value);
private:
    void recomputeFromSegmentAndOffset();
    quint64 m_address;
    quint64 m_offset;
    int m_segment;
};
