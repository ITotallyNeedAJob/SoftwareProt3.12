#pragma once
#include "qt_common.h"
#include "BaseModel.h"
class WatermarksModel : public BaseModel
{
    Q_OBJECT
public:
    explicit WatermarksModel(QObject *parent = Q_NULLPTR);
    virtual ~WatermarksModel();
};
