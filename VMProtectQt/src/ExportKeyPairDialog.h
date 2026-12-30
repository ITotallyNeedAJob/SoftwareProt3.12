#pragma once
#include "qt_common.h"
#include "Dialog.h"
class ExportKeyPairDialog : public Dialog
{
    Q_OBJECT
public:
    explicit ExportKeyPairDialog(QWidget *parent = Q_NULLPTR);
    virtual ~ExportKeyPairDialog();
    void bindWidgets(QPlainTextEdit *output);
public slots:
    void formatChanged(int format);
    void copyClicked();
    void helpClicked();
private:
    QPlainTextEdit *m_output;
};
