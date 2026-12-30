#include "StackDecoder.h"
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QFileDialog>
#include <QtCore/QFile>
StackDecoder::StackDecoder(QWidget * parent)
    : Dialog(parent)
    , m_fileEdit(Q_NULLPTR)
    , m_input(Q_NULLPTR)
    , m_output(Q_NULLPTR)
    , m_decodeButton(Q_NULLPTR)
{
    setWindowTitle(QStringLiteral("Stack Decoder"));
    m_fileEdit = new QLineEdit(this);
    m_fileEdit->setObjectName(QStringLiteral("stackFileEdit"));
    QPushButton *browse = new QPushButton(QStringLiteral("..."), this);
    browse->setMaximumWidth(32);
    m_input = new QPlainTextEdit(this);
    m_input->setObjectName(QStringLiteral("stackInput"));
    m_input->setPlaceholderText(QStringLiteral("Paste hex bytes, e.g. 48 65 6C 6C 6F"));
    m_output = new QPlainTextEdit(this);
    m_output->setObjectName(QStringLiteral("stackOutput"));
    m_output->setReadOnly(true);
    m_decodeButton = new QPushButton(QStringLiteral("Decode"), this);
    QPushButton *closeButton = new QPushButton(QStringLiteral("Close"), this);
    QHBoxLayout *fileRow = new QHBoxLayout();
    fileRow->addWidget(m_fileEdit, 1);
    fileRow->addWidget(browse);
    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addWidget(m_decodeButton);
    buttons->addStretch(1);
    buttons->addWidget(closeButton);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(fileRow);
    layout->addWidget(new QLabel(QStringLiteral("Input bytes (hex)"), this));
    layout->addWidget(m_input, 1);
    layout->addWidget(new QLabel(QStringLiteral("Decoded"), this));
    layout->addWidget(m_output, 1);
    layout->addLayout(buttons);
    connect(browse, SIGNAL(clicked()), this, SLOT(fileChanged()));
    connect(m_decodeButton, SIGNAL(clicked()), this, SLOT(decode()));
    connect(closeButton, SIGNAL(clicked()), this, SLOT(accept()));
}
StackDecoder::~StackDecoder()
{
}
void StackDecoder::bindWidgets(QLineEdit *fileEdit, QPlainTextEdit *input, QPlainTextEdit *output, QPushButton *decodeButton)
{
    m_fileEdit = fileEdit;
    m_input = input;
    m_output = output;
    m_decodeButton = decodeButton;
}
QString StackDecoder::decodedText() const
{
    return m_output ? m_output->toPlainText() : QString();
}
void StackDecoder::fileChanged()
{
    if (!m_fileEdit)
        return;
    QString file = m_fileEdit->text().trimmed();
    if (file.isEmpty() || !QFile::exists(file)) {
        file = QFileDialog::getOpenFileName(this, QStringLiteral("Open Binary"), QString(),
            QStringLiteral("Binary files (*.bin *.dat);;All files (*)"));
        if (file.isEmpty())
            return;
        m_fileEdit->setText(file);
    }
    QFile f(file);
    if (!f.open(QIODevice::ReadOnly)) {
        if (m_output)
            m_output->setPlainText(QStringLiteral("Cannot open %1").arg(file));
        return;
    }
    const QByteArray bytes = f.read(4096);
    const QByteArray hex = bytes.toHex();
    QString spaced;
    for (int i = 0; i < hex.size(); i += 2) {
        if (!spaced.isEmpty())
            spaced += QLatin1Char(' ');
        spaced += QString::fromLatin1(hex.mid(i, 2)).toUpper();
    }
    if (m_input)
        m_input->setPlainText(spaced);
    decode();
}
void StackDecoder::decode()
{
    if (!m_input || !m_output)
        return;
    const QString text = m_input->toPlainText();
    QString hex;
    for (int i = 0; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if ((c >= QLatin1Char('0') && c <= QLatin1Char('9'))
            || (c >= QLatin1Char('a') && c <= QLatin1Char('f'))
            || (c >= QLatin1Char('A') && c <= QLatin1Char('F')))
            hex.append(c);
    }
    if (hex.isEmpty() || (hex.size() % 2) != 0) {
        m_output->setPlainText(QStringLiteral("Invalid hex input: %1 nibbles").arg(hex.size()));
        if (m_decodeButton)
            m_decodeButton->setEnabled(false);
        return;
    }
    if (m_decodeButton)
        m_decodeButton->setEnabled(true);
    const QByteArray bytes = QByteArray::fromHex(hex.toLatin1());
    const int width = 16;
    QString out;
    for (int off = 0; off < bytes.size(); off += width) {
        const QByteArray row = bytes.mid(off, width);
        QString hexPart;
        QString asciiPart;
        for (int i = 0; i < row.size(); ++i) {
            const unsigned char b = static_cast<unsigned char>(row.at(i));
            hexPart += QStringLiteral("%1 ").arg(b, 2, 16, QLatin1Char('0'));
            asciiPart += (b >= 0x20 && b < 0x7f) ? QLatin1Char(b) : QLatin1Char('.');
        }
        out += QStringLiteral("%1  %2 %3\n").arg(off, 6, 16, QLatin1Char('0')).arg(hexPart, -48).arg(asciiPart);
    }
    QString strings;
    QString current;
    for (int i = 0; i < bytes.size(); ++i) {
        const unsigned char b = static_cast<unsigned char>(bytes.at(i));
        if (b >= 0x20 && b < 0x7f) {
            current.append(QLatin1Char(b));
        } else if (current.size() >= 4) {
            strings += current + QLatin1Char('\n');
            current.clear();
        } else {
            current.clear();
        }
    }
    if (current.size() >= 4)
        strings += current + QLatin1Char('\n');
    m_output->setPlainText(out + QStringLiteral("\nStrings:\n") + strings);
}
