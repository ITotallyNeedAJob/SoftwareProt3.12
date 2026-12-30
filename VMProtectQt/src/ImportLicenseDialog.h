#pragma once
#include "qt_common.h"
#include "Dialog.h"
class QPushButton;
class ImportLicenseDialog : public Dialog
{
    Q_OBJECT
public:
    explicit ImportLicenseDialog(QWidget *parent = Q_NULLPTR);
    virtual ~ImportLicenseDialog();
    void bindWidgets(QLineEdit *serialEdit, QLabel *statusLabel, QAbstractButton *okButton);
    QString serialNumber() const;
public slots:
    void serialChanged();
    void loadFromFile();
    void helpClicked();
private:
    QLineEdit *m_serialEdit;
    QLabel *m_statusLabel;
    QAbstractButton *m_okButton;
};
