#include "WatermarkDialog.h"
#include <QtCore/QDateTime>
WatermarkDialog::WatermarkDialog(QWidget * parent)
    : Dialog(parent)
    , m_okButton(Q_NULLPTR)
    , m_nameEdit(Q_NULLPTR)
    , m_source(Q_NULLPTR)
{
}
WatermarkDialog::~WatermarkDialog()
{
}
void WatermarkDialog::bindWidgets(QAbstractButton *okButton, QLineEdit *nameEdit, const QString *source)
{
    m_okButton = okButton;
    m_nameEdit = nameEdit;
    m_source = source;
}
void WatermarkDialog::okButtonClicked()
{
    const bool nameOk = m_nameEdit && !m_nameEdit->text().trimmed().isEmpty();
    const bool sourceOk = m_source && !m_source->isEmpty();
    if (m_okButton)
        m_okButton->setEnabled(nameOk && sourceOk);
    if (nameOk && sourceOk)
        accept();
}
void WatermarkDialog::changed()
{
    if (!m_okButton)
        return;
    const bool nameOk = m_nameEdit && !m_nameEdit->text().isEmpty();
    const bool sourceOk = m_source && !m_source->isEmpty();
    m_okButton->setEnabled(nameOk && sourceOk);
}
void WatermarkDialog::generateClicked()
{
    quint32 state = static_cast<quint32>(QDateTime::currentMSecsSinceEpoch() & 0xffffffffULL);
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    QString value;
    for (int i = 0; i < 8; ++i) {
        state = state * 1664525u + 1013904223u;
        value += QStringLiteral("%1").arg((state >> 16) & 0xffffu, 4, 16, QLatin1Char('0')).toUpper();
    }
    if (m_source) {
        *const_cast<QString *>(m_source) = value;
        changed();
    }
}
void WatermarkDialog::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
