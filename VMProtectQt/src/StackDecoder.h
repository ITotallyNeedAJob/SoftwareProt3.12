#pragma once
#include "qt_common.h"
#include "Dialog.h"
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class StackDecoder : public Dialog
{
    Q_OBJECT
public:
    explicit StackDecoder(QWidget *parent = Q_NULLPTR);
    virtual ~StackDecoder();
    void bindWidgets(QLineEdit *fileEdit, QPlainTextEdit *input, QPlainTextEdit *output, QPushButton *decodeButton);
    QString decodedText() const;
public slots:
    void fileChanged();
    void decode();
private:
    QLineEdit *m_fileEdit;
    QPlainTextEdit *m_input;
    QPlainTextEdit *m_output;
    QPushButton *m_decodeButton;
};
