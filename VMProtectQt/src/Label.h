#pragma once
#include "qt_common.h"
class Label : public QLabel
{
    Q_OBJECT
public:
    explicit Label(QWidget *parent = Q_NULLPTR);
    virtual ~Label();
signals:
    void doubleClicked();
};
