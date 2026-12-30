#pragma once
#include "qt_common.h"
class WatermarksTreeDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit WatermarksTreeDelegate(QObject *parent = Q_NULLPTR);
    virtual ~WatermarksTreeDelegate();
};
