#include "LicenseDialog.h"
#include <QtWidgets/QCheckBox>
LicenseDialog::LicenseDialog(QWidget * parent)
    : Dialog(parent)
    , m_nameEdit(Q_NULLPTR)
    , m_emailEdit(Q_NULLPTR)
    , m_serialNameCheck(Q_NULLPTR)
    , m_serialNameEdit(Q_NULLPTR)
    , m_serialEmailCheck(Q_NULLPTR)
    , m_serialEmailEdit(Q_NULLPTR)
    , m_hwidCheck(Q_NULLPTR)
    , m_hwidEdit(Q_NULLPTR)
    , m_expirationCheck(Q_NULLPTR)
    , m_timeLimitCheck(Q_NULLPTR)
    , m_maxBuildDateCheck(Q_NULLPTR)
    , m_userDataCheck(Q_NULLPTR)
    , m_userData(Q_NULLPTR)
{
}
LicenseDialog::~LicenseDialog()
{
}
void LicenseDialog::bindWidgets(QLineEdit *nameEdit, QLineEdit *emailEdit,
                                QCheckBox *serialNameCheck, QLineEdit *serialNameEdit,
                                QCheckBox *serialEmailCheck, QLineEdit *serialEmailEdit,
                                QCheckBox *hwidCheck, QLineEdit *hwidEdit,
                                QCheckBox *expirationCheck, QCheckBox *timeLimitCheck,
                                QCheckBox *maxBuildDateCheck, QCheckBox *userDataCheck,
                                QString *userData)
{
    m_nameEdit = nameEdit;
    m_emailEdit = emailEdit;
    m_serialNameCheck = serialNameCheck;
    m_serialNameEdit = serialNameEdit;
    m_serialEmailCheck = serialEmailCheck;
    m_serialEmailEdit = serialEmailEdit;
    m_hwidCheck = hwidCheck;
    m_hwidEdit = hwidEdit;
    m_expirationCheck = expirationCheck;
    m_timeLimitCheck = timeLimitCheck;
    m_maxBuildDateCheck = maxBuildDateCheck;
    m_userDataCheck = userDataCheck;
    m_userData = userData;
}
void LicenseDialog::okButtonClicked()
{
    const bool hasName = m_nameEdit && !m_nameEdit->text().trimmed().isEmpty();
    const bool hasEmail = m_emailEdit && !m_emailEdit->text().trimmed().isEmpty();
    if (hasName || hasEmail)
        accept();
}
void LicenseDialog::nameChanged()
{
    if (m_nameEdit && m_serialNameEdit)
        m_serialNameEdit->setText(m_nameEdit->text());
}
void LicenseDialog::emailChanged()
{
    if (m_emailEdit && m_serialEmailEdit)
        m_serialEmailEdit->setText(m_emailEdit->text());
}
void LicenseDialog::serialNameChanged()
{
    if (m_serialNameCheck && m_serialNameEdit)
        m_serialNameCheck->setChecked(!m_serialNameEdit->text().isEmpty());
}
void LicenseDialog::serialEmailChanged()
{
    if (m_serialEmailCheck && m_serialEmailEdit)
        m_serialEmailCheck->setChecked(!m_serialEmailEdit->text().isEmpty());
}
void LicenseDialog::HWIDChanged()
{
    if (m_hwidCheck && m_hwidEdit)
        m_hwidCheck->setChecked(!m_hwidEdit->text().isEmpty());
}
void LicenseDialog::expirationDateChanged()
{
    if (m_expirationCheck)
        m_expirationCheck->setChecked(true);
}
void LicenseDialog::timeLimitChanged()
{
    if (m_timeLimitCheck)
        m_timeLimitCheck->setChecked(true);
}
void LicenseDialog::maxBuildDateChanged()
{
    if (m_maxBuildDateCheck)
        m_maxBuildDateCheck->setChecked(true);
}
void LicenseDialog::userDataChanged()
{
    if (m_userDataCheck)
        m_userDataCheck->setChecked(m_userData && !m_userData->isEmpty());
}
void LicenseDialog::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
