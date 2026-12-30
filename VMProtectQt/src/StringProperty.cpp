#include "StringProperty.h"
StringProperty::StringProperty(QObject * parent)
    : Property(parent)
    , m_value(QString())
{
}
StringProperty::~StringProperty()
{
}
void StringProperty::editorChanged(const QString & value)
{
    if (m_value != value) {
        m_value = value;
        emit valueChanged(value);
        emit changed(this);
    }
}
