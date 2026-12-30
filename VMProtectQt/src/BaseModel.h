#pragma once
#include "qt_common.h"
class BaseModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit BaseModel(QObject *parent = Q_NULLPTR);
    virtual ~BaseModel();
signals:
    void nodeUpdated(ProjectNode* node);
    void nodeRemoved(ProjectNode* node);
    void objectRemoved(void* object);
};
