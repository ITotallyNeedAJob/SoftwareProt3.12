#pragma once
#include "qt_common.h"
class MapFunctionBundleListModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit MapFunctionBundleListModel(QObject *parent = Q_NULLPTR);
    virtual ~MapFunctionBundleListModel();
};
