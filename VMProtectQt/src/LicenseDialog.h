#pragma once
#include "qt_common.h"
#include "Dialog.h"
class QCheckBox;
class LicenseDialog : public Dialog
{
    Q_OBJECT
public:
    explicit LicenseDialog(QWidget *parent = Q_NULLPTR);
    virtual ~LicenseDialog();
    void bindWidgets(QLineEdit *nameEdit, QLineEdit *emailEdit,
                     QCheckBox *serialNameCheck, QLineEdit *serialNameEdit,
                     QCheckBox *serialEmailCheck, QLineEdit *serialEmailEdit,
                     QCheckBox *hwidCheck, QLineEdit *hwidEdit,
                     QCheckBox *expirationCheck, QCheckBox *timeLimitCheck,
                     QCheckBox *maxBuildDateCheck, QCheckBox *userDataCheck,
                     QString *userData);
public slots:
    void okButtonClicked();
    void nameChanged();
    void emailChanged();
    void serialNameChanged();
    void serialEmailChanged();
    void HWIDChanged();
    void expirationDateChanged();
    void timeLimitChanged();
    void maxBuildDateChanged();
    void userDataChanged();
    void helpClicked();
private:
    QLineEdit *m_nameEdit;
    QLineEdit *m_emailEdit;
    QCheckBox *m_serialNameCheck;
    QLineEdit *m_serialNameEdit;
    QCheckBox *m_serialEmailCheck;
    QLineEdit *m_serialEmailEdit;
    QCheckBox *m_hwidCheck;
    QLineEdit *m_hwidEdit;
    QCheckBox *m_expirationCheck;
    QCheckBox *m_timeLimitCheck;
    QCheckBox *m_maxBuildDateCheck;
    QCheckBox *m_userDataCheck;
    QString *m_userData;
};
