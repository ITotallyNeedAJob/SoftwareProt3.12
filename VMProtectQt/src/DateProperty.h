#pragma once
#include "qt_common.h"
#include "Property.h"
class DateProperty : public Property
{
    Q_OBJECT
public:
    explicit DateProperty(QObject *parent = Q_NULLPTR);
    virtual ~DateProperty();
    QDate value() const { return m_value; }
signals:
    void valueChanged(const QDate & value);
public slots:
    void editorChanged(const QDate & value);
private:
    QDate m_value;
};
