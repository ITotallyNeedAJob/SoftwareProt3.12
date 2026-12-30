#pragma once
#include "qt_common.h"
#include "BaseModel.h"
class ProjectModel : public BaseModel
{
    Q_OBJECT
public:
    explicit ProjectModel(QObject *parent = Q_NULLPTR);
    virtual ~ProjectModel();
signals:
    void modified();
};
