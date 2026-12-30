#pragma once
#include "qt_common.h"
class DisasmView : public QTableView
{
    Q_OBJECT
public:
    explicit DisasmView(QWidget *parent = Q_NULLPTR);
    virtual ~DisasmView();
};
