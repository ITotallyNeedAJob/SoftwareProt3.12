#pragma once
#include "qt_common.h"
class ValueEdit : public QSpinBox
{
    Q_OBJECT
public:
    explicit ValueEdit(QWidget *parent = Q_NULLPTR);
    virtual ~ValueEdit();
};
