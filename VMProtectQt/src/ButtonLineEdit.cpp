#include "ButtonLineEdit.h"
ButtonLineEdit::ButtonLineEdit(QWidget * parent)
    : QLineEdit(parent)
{
}
ButtonLineEdit::~ButtonLineEdit()
{
}
void ButtonLineEdit::buttonClicked()
{
    if (!text().trimmed().isEmpty())
        emit editingFinished();
}
