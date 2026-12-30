#pragma once
#include "qt_common.h"
class TreePropertyEditor : public QTreeView
{
    Q_OBJECT
public:
    explicit TreePropertyEditor(QWidget *parent = Q_NULLPTR);
    virtual ~TreePropertyEditor();
public slots:
    void dataChanged(const QModelIndex & topLeft, const QModelIndex & bottomRight, const QVector<int> & roles);
    void dataChanged(const QModelIndex & topLeft, const QModelIndex & bottomRight);
};
