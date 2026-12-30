#include "AddressCalculator.h"
namespace {
const quint64 kSegmentSize = 0x10000ULL;
}
AddressCalculator::AddressCalculator(QObject * parent)
    : PropertyManager(parent)
    , m_address(0)
    , m_offset(0)
    , m_segment(0)
{
}
AddressCalculator::~AddressCalculator()
{
}
bool AddressCalculator::parseNumber(const QString &text, quint64 &value)
{
    QString t = text.trimmed();
    if (t.isEmpty())
        return false;
    bool ok = false;
    if (t.startsWith(QStringLiteral("0x"), Qt::CaseInsensitive)) {
        value = t.mid(2).toULongLong(&ok, 16);
    } else if (t.contains(QLatin1Char(':'))) {
        const QStringList parts = t.split(QLatin1Char(':'));
        if (parts.size() == 2) {
            const quint64 seg = parts.at(0).toULongLong(&ok, 16);
            const quint64 off = parts.at(1).toULongLong(&ok, 16);
            value = seg * kSegmentSize + off;
            return ok;
        }
        return false;
    } else if (t.contains(QLatin1Char('.'))) {
        const QStringList parts = t.split(QLatin1Char('.'));
        if (parts.size() == 2) {
            const quint64 seg = parts.at(0).toULongLong(&ok, 16);
            const quint64 off = parts.at(1).toULongLong(&ok, 16);
            value = seg * kSegmentSize + off;
            return ok;
        }
        return false;
    } else {
        value = t.toULongLong(&ok, t.size() > 8 ? 10 : 16);
        if (!ok)
            value = t.toULongLong(&ok, 16);
    }
    return ok;
}
void AddressCalculator::addressChanged(const QString & value)
{
    quint64 parsed = 0;
    if (!parseNumber(value, parsed))
        return;
    m_address = parsed;
    m_segment = static_cast<int>(m_address / kSegmentSize);
    m_offset = m_address % kSegmentSize;
}
void AddressCalculator::offsetChanged(const QString & value)
{
    quint64 parsed = 0;
    if (!parseNumber(value, parsed))
        return;
    m_offset = parsed;
    recomputeFromSegmentAndOffset();
}
void AddressCalculator::segmentChanged(int value)
{
    if (value < 0 || value > 0xFFFF)
        return;
    m_segment = value;
    recomputeFromSegmentAndOffset();
}
void AddressCalculator::recomputeFromSegmentAndOffset()
{
    m_address = static_cast<quint64>(m_segment) * kSegmentSize + m_offset;
}
