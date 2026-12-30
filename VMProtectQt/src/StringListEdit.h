#pragma once
#include "qt_common.h"
class StringListEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit StringListEdit(QWidget *parent = Q_NULLPTR);
    virtual ~StringListEdit();
signals:
    void textChanged(const QString & string);
public slots:
    void slotTextChanged();
};
