#pragma once
#include "qt_common.h"
#include "Property.h"
class EnumProperty : public Property
{
    Q_OBJECT
public:
    explicit EnumProperty(QObject *parent = Q_NULLPTR);
    virtual ~EnumProperty();
    int value() const { return m_value; }
signals:
    void valueChanged(int value);
public slots:
    void editorChanged(int value);
private:
    int m_value;
};
