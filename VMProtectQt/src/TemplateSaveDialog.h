#pragma once
#include "qt_common.h"
#include "Dialog.h"
class TemplateSaveDialog : public Dialog
{
    Q_OBJECT
public:
    explicit TemplateSaveDialog(QWidget *parent = Q_NULLPTR);
    virtual ~TemplateSaveDialog();
    void bindWidgets(QLineEdit *nameEdit, QAbstractButton *okButton);
public slots:
    void okButtonClicked();
    void helpClicked();
    void nameChanged();
private:
    QLineEdit *m_nameEdit;
    QAbstractButton *m_okButton;
};
