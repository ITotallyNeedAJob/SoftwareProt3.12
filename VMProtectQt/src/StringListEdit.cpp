#include "StringListEdit.h"
StringListEdit::StringListEdit(QWidget * parent)
    : QPlainTextEdit(parent)
{
}
StringListEdit::~StringListEdit()
{
}
void StringListEdit::slotTextChanged()
{
    emit textChanged(toPlainText());
}
