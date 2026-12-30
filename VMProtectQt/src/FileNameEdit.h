#pragma once
#include "qt_common.h"
#include "ButtonLineEdit.h"
class FileNameEdit : public ButtonLineEdit
{
    Q_OBJECT
public:
    explicit FileNameEdit(QWidget *parent = Q_NULLPTR);
    virtual ~FileNameEdit();
signals:
    void fileOpened(const QString & value);
public slots:
    void buttonClicked();
};
