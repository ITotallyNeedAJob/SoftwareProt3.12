#include "EnumProperty.h"
EnumProperty::EnumProperty(QObject * parent)
    : Property(parent)
    , m_value(0)
{
}
EnumProperty::~EnumProperty()
{
}
void EnumProperty::editorChanged(int value)
{
    if (m_value != value) {
        m_value = value;
        emit valueChanged(value);
        emit changed(this);
    }
}
