#include "ValueProperty.h"
ValueProperty::ValueProperty(QObject * parent)
    : Property(parent)
    , m_value(0)
{
}
ValueProperty::~ValueProperty()
{
}
void ValueProperty::editorChanged(int value)
{
    if (m_value != value) {
        m_value = value;
        emit valueChanged(value);
        emit changed(this);
    }
}
