#pragma once
#include "qt_common.h"
#include "Property.h"
class CompilationTypeProperty : public Property
{
    Q_OBJECT
public:
    explicit CompilationTypeProperty(QObject *parent = Q_NULLPTR);
    virtual ~CompilationTypeProperty();
    quint8 value() const { return m_value; }
signals:
    void valueChanged(CompilationType value);
public slots:
    void editorChanged(int value);
private:
    quint8 m_value;
};
