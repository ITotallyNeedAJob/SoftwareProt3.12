#pragma once
#include "qt_common.h"
class TabWidget : public QTabWidget
{
    Q_OBJECT
public:
    explicit TabWidget(QWidget *parent = Q_NULLPTR);
    virtual ~TabWidget();
signals:
    void resized();
};
