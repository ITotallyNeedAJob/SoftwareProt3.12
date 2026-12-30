#pragma once
#include "qt_common.h"
#include "Property.h"
class FileNameProperty : public Property
{
    Q_OBJECT
public:
    explicit FileNameProperty(QObject *parent = Q_NULLPTR);
    virtual ~FileNameProperty();
    QString value() const { return m_value; }
signals:
    void valueChanged(const QString & value);
public slots:
    void editorChanged(const QString & value);
private:
    QString m_value;
};
