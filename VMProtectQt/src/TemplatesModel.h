#pragma once
#include "qt_common.h"
#include "BaseModel.h"
class TemplatesModel : public BaseModel
{
    Q_OBJECT
public:
    explicit TemplatesModel(QObject *parent = Q_NULLPTR);
    virtual ~TemplatesModel();
};
