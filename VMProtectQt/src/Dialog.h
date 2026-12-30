#pragma once
#include "qt_common.h"
class Dialog : public QDialog
{
    Q_OBJECT
public:
    explicit Dialog(QWidget *parent = Q_NULLPTR);
    virtual ~Dialog();
};
