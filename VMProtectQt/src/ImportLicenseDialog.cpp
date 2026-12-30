#include "ImportLicenseDialog.h"
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QFileDialog>
ImportLicenseDialog::ImportLicenseDialog(QWidget * parent)
    : Dialog(parent)
    , m_serialEdit(Q_NULLPTR)
    , m_statusLabel(Q_NULLPTR)
    , m_okButton(Q_NULLPTR)
{
    setWindowTitle(QStringLiteral("Import License"));
    m_serialEdit = new QLineEdit(this);
    m_serialEdit->setObjectName(QStringLiteral("serialEdit"));
    m_serialEdit->setPlaceholderText(QStringLiteral("Serial number"));
    m_statusLabel = new QLabel(QStringLiteral("Enter or load a serial number"), this);
    m_statusLabel->setObjectName(QStringLiteral("serialStatus"));
    QPushButton *loadButton = new QPushButton(QStringLiteral("Load From File..."), this);
    QPushButton *okButton = new QPushButton(QStringLiteral("OK"), this);
    QPushButton *cancelButton = new QPushButton(QStringLiteral("Cancel"), this);
    QPushButton *helpButton = new QPushButton(QStringLiteral("Help"), this);
    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addWidget(helpButton);
    buttons->addStretch(1);
    buttons->addWidget(okButton);
    buttons->addWidget(cancelButton);
    QHBoxLayout *fileRow = new QHBoxLayout();
    fileRow->addWidget(m_serialEdit, 1);
    fileRow->addWidget(loadButton);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(fileRow);
    layout->addWidget(m_statusLabel);
    layout->addLayout(buttons);
    bindWidgets(m_serialEdit, m_statusLabel, okButton);
    connect(m_serialEdit, SIGNAL(textChanged(QString)), this, SLOT(serialChanged()));
    connect(okButton, SIGNAL(clicked()), this, SLOT(accept()));
    connect(cancelButton, SIGNAL(clicked()), this, SLOT(reject()));
    connect(helpButton, SIGNAL(clicked()), this, SLOT(helpClicked()));
    connect(loadButton, SIGNAL(clicked()), this, SLOT(loadFromFile()));
    serialChanged();
}
ImportLicenseDialog::~ImportLicenseDialog()
{
}
void ImportLicenseDialog::bindWidgets(QLineEdit *serialEdit, QLabel *statusLabel, QAbstractButton *okButton)
{
    m_serialEdit = serialEdit;
    m_statusLabel = statusLabel;
    m_okButton = okButton;
}
QString ImportLicenseDialog::serialNumber() const
{
    return m_serialEdit ? m_serialEdit->text().trimmed() : QString();
}
void ImportLicenseDialog::loadFromFile()
{
    const QString file = QFileDialog::getOpenFileName(this, QStringLiteral("Load Serial Number"), QString(),
        QStringLiteral("License files (*.vmpkey *.txt *.lic);;All files (*)"));
    if (file.isEmpty() || !m_serialEdit)
        return;
    QFile f(file);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    m_serialEdit->setText(QString::fromUtf8(f.readAll()).trimmed());
}
void ImportLicenseDialog::serialChanged()
{
    const QString serial = serialNumber();
    bool valid = false;
    QString status;
    if (serial.isEmpty()) {
        status = QStringLiteral("Enter or load a serial number");
    } else {
        const QByteArray bytes = serial.toLatin1();
        bool charsOk = true;
        for (int i = 0; i < bytes.size(); ++i) {
            const char c = bytes.at(i);
            const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
                || (c >= '0' && c <= '9') || c == '+' || c == '/' || c == '=' || c == '-';
            if (!ok) {
                charsOk = false;
                break;
            }
        }
        valid = charsOk && serial.size() >= 16;
        status = valid ? QStringLiteral("Serial number format OK (%1 characters)").arg(serial.size())
                       : QStringLiteral("Invalid serial number (base64, at least 16 characters required)");
    }
    if (m_statusLabel)
        m_statusLabel->setText(status);
    if (m_okButton)
        m_okButton->setEnabled(valid);
}
void ImportLicenseDialog::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
