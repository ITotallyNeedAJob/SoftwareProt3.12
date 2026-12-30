#include "CompilationTypeProperty.h"
CompilationTypeProperty::CompilationTypeProperty(QObject * parent)
    : Property(parent)
    , m_value(0)
{
}
CompilationTypeProperty::~CompilationTypeProperty()
{
}
void CompilationTypeProperty::editorChanged(int value)
{
    const quint8 byte = static_cast<quint8>(value);
    if (m_value != byte) {
        m_value = byte;
        emit valueChanged(static_cast<CompilationType>(byte));
        emit changed(this);
    }
}
