#pragma once
#include "qt_common.h"
#include "ButtonLineEdit.h"
class WatermarkEdit : public ButtonLineEdit
{
    Q_OBJECT
public:
    explicit WatermarkEdit(QWidget *parent = Q_NULLPTR);
    virtual ~WatermarkEdit();
public slots:
    void buttonClicked();
};
