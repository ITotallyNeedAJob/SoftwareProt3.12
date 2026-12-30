#pragma once
#include "qt_common.h"
#include "Dialog.h"
class QDialogButtonBox;
class MessageDialog : public Dialog
{
    Q_OBJECT
public:
    explicit MessageDialog(QWidget *parent = Q_NULLPTR);
    virtual ~MessageDialog();
    void bindWidgets(QDialogButtonBox *buttonBox);
public slots:
    void buttonClicked(QAbstractButton* button);
private:
    QDialogButtonBox *m_buttonBox;
    QAbstractButton *m_button;
};
