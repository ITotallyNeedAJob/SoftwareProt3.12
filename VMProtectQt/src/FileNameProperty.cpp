#include "FileNameProperty.h"
FileNameProperty::FileNameProperty(QObject * parent)
    : Property(parent)
    , m_value(QString())
{
}
FileNameProperty::~FileNameProperty()
{
}
void FileNameProperty::editorChanged(const QString & value)
{
    if (m_value != value) {
        m_value = value;
        emit valueChanged(value);
        emit changed(this);
    }
}
