#pragma once
#include "qt_common.h"
#include "Property.h"
class BoolProperty : public Property
{
    Q_OBJECT
public:
    explicit BoolProperty(QObject *parent = Q_NULLPTR);
    virtual ~BoolProperty();
    bool value() const { return m_value; }
signals:
    void valueChanged(bool value);
public slots:
    void editorChanged(bool value);
private:
    friend class CorePropertyManager;
    bool m_value;
};
