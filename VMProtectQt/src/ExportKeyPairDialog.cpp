#include "ExportKeyPairDialog.h"
#include <QtGui/QClipboard>
ExportKeyPairDialog::ExportKeyPairDialog(QWidget * parent)
    : Dialog(parent)
    , m_output(Q_NULLPTR)
{
}
ExportKeyPairDialog::~ExportKeyPairDialog()
{
}
void ExportKeyPairDialog::bindWidgets(QPlainTextEdit *output)
{
    m_output = output;
}
void ExportKeyPairDialog::formatChanged(int format)
{
    if (!m_output)
        return;
    QString text = m_output->toPlainText();
    if (text.isEmpty())
        return;
    if (format == 1) {
        text.remove(QStringLiteral("-----BEGIN "));
        text.remove(QStringLiteral("-----END "));
    } else if (!text.contains(QStringLiteral("-----BEGIN "))) {
        text = QStringLiteral("-----BEGIN KEY DATA-----\n") + text
            + QStringLiteral("\n-----END KEY DATA-----");
    }
    m_output->setPlainText(text);
}
void ExportKeyPairDialog::copyClicked()
{
    QClipboard *clipboard = QApplication::clipboard();
    if (!clipboard || !m_output)
        return;
    clipboard->setText(m_output->toPlainText(), QClipboard::Clipboard);
}
void ExportKeyPairDialog::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
