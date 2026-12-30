#pragma once
#include "qt_common.h"
#include "ButtonLineEdit.h"
class SearchLineEdit : public ButtonLineEdit
{
    Q_OBJECT
public:
    explicit SearchLineEdit(QWidget *parent = Q_NULLPTR);
    virtual ~SearchLineEdit();
    void bindButton(QAbstractButton *button);
public slots:
    void buttonClicked();
    void updateButton(const QString & text);
private:
    QAbstractButton *m_button;
};
