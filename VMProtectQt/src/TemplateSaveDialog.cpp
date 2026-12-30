#include "TemplateSaveDialog.h"
TemplateSaveDialog::TemplateSaveDialog(QWidget * parent)
    : Dialog(parent)
    , m_nameEdit(Q_NULLPTR)
    , m_okButton(Q_NULLPTR)
{
}
TemplateSaveDialog::~TemplateSaveDialog()
{
}
void TemplateSaveDialog::bindWidgets(QLineEdit *nameEdit, QAbstractButton *okButton)
{
    m_nameEdit = nameEdit;
    m_okButton = okButton;
}
void TemplateSaveDialog::okButtonClicked()
{
    if (!m_nameEdit || m_nameEdit->text().trimmed().isEmpty())
        return;
    accept();
}
void TemplateSaveDialog::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
void TemplateSaveDialog::nameChanged()
{
    if (m_okButton && m_nameEdit)
        m_okButton->setEnabled(!m_nameEdit->text().isEmpty());
}
