#include "EnumEdit.h"
EnumEdit::EnumEdit(QWidget * parent)
    : QComboBox(parent)
{
}
EnumEdit::~EnumEdit()
{
}
void EnumEdit::editDoubleClicked()
{
    const int next = currentIndex() + 1;
    setCurrentIndex((next >= count()) ? 0 : next);
}
