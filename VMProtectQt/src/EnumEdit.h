#pragma once
#include "qt_common.h"
class EnumEdit : public QComboBox
{
    Q_OBJECT
public:
    explicit EnumEdit(QWidget *parent = Q_NULLPTR);
    virtual ~EnumEdit();
signals:
    void dropDown();
public slots:
    void editDoubleClicked();
};
