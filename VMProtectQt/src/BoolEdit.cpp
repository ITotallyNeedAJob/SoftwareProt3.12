#include "BoolEdit.h"
BoolEdit::BoolEdit(QWidget * parent)
    : EnumEdit(parent)
{
}
BoolEdit::~BoolEdit()
{
}
void BoolEdit::slotCurrentIndexChanged(int value)
{
    emit toggled(value == 1);
}
