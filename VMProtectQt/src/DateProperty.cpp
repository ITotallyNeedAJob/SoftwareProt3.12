#include "DateProperty.h"
DateProperty::DateProperty(QObject * parent)
    : Property(parent)
    , m_value(QDate())
{
}
DateProperty::~DateProperty()
{
}
void DateProperty::editorChanged(const QDate & value)
{
    if (m_value != value) {
        m_value = value;
        emit valueChanged(value);
        emit changed(this);
    }
}
