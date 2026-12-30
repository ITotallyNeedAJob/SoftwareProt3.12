#pragma once
#include "qt_common.h"
class LineEditHelper : public QLineEdit
{
    Q_OBJECT
public:
    explicit LineEditHelper(QWidget *parent = Q_NULLPTR);
    virtual ~LineEditHelper();
signals:
    void doubleClicked();
};
