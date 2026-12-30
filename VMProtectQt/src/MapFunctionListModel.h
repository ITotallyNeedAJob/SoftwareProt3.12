#pragma once
#include "qt_common.h"
class MapFunctionListModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit MapFunctionListModel(QObject *parent = Q_NULLPTR);
    virtual ~MapFunctionListModel();
};
