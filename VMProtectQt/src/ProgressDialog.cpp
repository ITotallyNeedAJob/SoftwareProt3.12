#include "ProgressDialog.h"
#include <QtWidgets/QProgressBar>
ProgressDialog::ProgressDialog(QWidget * parent)
    : Dialog(parent)
    , m_progressBar(Q_NULLPTR)
    , m_captionLabel(Q_NULLPTR)
{
}
ProgressDialog::~ProgressDialog()
{
}
void ProgressDialog::bindWidgets(QProgressBar *bar, QLabel *captionLabel)
{
    m_progressBar = bar;
    m_captionLabel = captionLabel;
}
void ProgressDialog::startProgress(const QString & caption, qulonglong max)
{
    if (m_captionLabel)
        m_captionLabel->setText(caption);
    if (m_progressBar) {
        m_progressBar->setValue(0);
        m_progressBar->setMaximum(static_cast<int>(max));
    }
}
void ProgressDialog::stepProgress(qulonglong value)
{
    if (!m_progressBar)
        return;
    const int current = m_progressBar->value();
    m_progressBar->setValue(current + static_cast<int>(value));
}
void ProgressDialog::notify(NotificationType type, BaseObject* sender, const QString & message)
{
    Q_UNUSED(sender);
    const int typeValue = static_cast<int>(type);
    if (m_captionLabel) {
        m_captionLabel->setToolTip(message);
        if (typeValue == 2 || typeValue == 1)
            m_captionLabel->setText(message);
    }
    setWindowTitle(QStringLiteral("VMProtect - %1").arg(message));
}
void ProgressDialog::cancelClicked()
{
    emit cancel();
}
