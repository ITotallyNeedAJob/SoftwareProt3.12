#pragma once
#include "qt_common.h"
#include "Dialog.h"
class WatermarkDialog : public Dialog
{
    Q_OBJECT
public:
    explicit WatermarkDialog(QWidget *parent = Q_NULLPTR);
    virtual ~WatermarkDialog();
    void bindWidgets(QAbstractButton *okButton, QLineEdit *nameEdit, const QString *source);
public slots:
    void okButtonClicked();
    void changed();
    void generateClicked();
    void helpClicked();
private:
    QAbstractButton *m_okButton;
    QLineEdit *m_nameEdit;
    const QString *m_source;
};
