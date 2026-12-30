#include "BoolProperty.h"
BoolProperty::BoolProperty(QObject * parent)
    : Property(parent)
    , m_value(false)
{
}
BoolProperty::~BoolProperty()
{
}
void BoolProperty::editorChanged(bool value)
{
    if (m_value != value) {
        m_value = value;
        emit valueChanged(value);
        emit changed(this);
    }
}
