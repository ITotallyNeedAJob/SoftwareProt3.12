#pragma once
#include "qt_common.h"
class PropertyEditorDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit PropertyEditorDelegate(QObject *parent = Q_NULLPTR);
    virtual ~PropertyEditorDelegate();
};
