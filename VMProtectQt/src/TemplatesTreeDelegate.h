#pragma once
#include "qt_common.h"
class TemplatesTreeDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit TemplatesTreeDelegate(QObject *parent = Q_NULLPTR);
    virtual ~TemplatesTreeDelegate();
};
