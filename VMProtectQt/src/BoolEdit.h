#pragma once
#include "qt_common.h"
#include "EnumEdit.h"
class BoolEdit : public EnumEdit
{
    Q_OBJECT
public:
    explicit BoolEdit(QWidget *parent = Q_NULLPTR);
    virtual ~BoolEdit();
signals:
    void toggled(bool value);
public slots:
    void slotCurrentIndexChanged(int value);
};
