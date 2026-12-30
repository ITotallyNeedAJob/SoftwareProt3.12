#pragma once
#include "qt_common.h"
#include "Property.h"
class WatermarkProperty : public Property
{
    Q_OBJECT
public:
    explicit WatermarkProperty(QObject *parent = Q_NULLPTR);
    virtual ~WatermarkProperty();
    QString value() const { return m_value; }
signals:
    void valueChanged(const QString & value);
public slots:
    void editorChanged(const QString & value);
private:
    QString m_value;
};
