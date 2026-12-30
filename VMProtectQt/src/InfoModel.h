#pragma once
#include "qt_common.h"
#include "BaseModel.h"
class InfoModel : public BaseModel
{
    Q_OBJECT
public:
    explicit InfoModel(QObject *parent = Q_NULLPTR);
    virtual ~InfoModel();
signals:
    void modified();
};
