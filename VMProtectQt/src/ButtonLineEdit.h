#pragma once
#include "qt_common.h"
class ButtonLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit ButtonLineEdit(QWidget *parent = Q_NULLPTR);
    virtual ~ButtonLineEdit();
public slots:
    void buttonClicked();
};
