#include "WatermarkProperty.h"
WatermarkProperty::WatermarkProperty(QObject * parent)
    : Property(parent)
    , m_value(QString())
{
}
WatermarkProperty::~WatermarkProperty()
{
}
void WatermarkProperty::editorChanged(const QString & value)
{
    if (m_value != value) {
        m_value = value;
        emit valueChanged(value);
        emit changed(this);
    }
}
