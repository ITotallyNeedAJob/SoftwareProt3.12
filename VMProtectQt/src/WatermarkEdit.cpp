#include "WatermarkEdit.h"
#include <QtWidgets/QInputDialog>
WatermarkEdit::WatermarkEdit(QWidget * parent)
    : ButtonLineEdit(parent)
{
}
WatermarkEdit::~WatermarkEdit()
{
}
void WatermarkEdit::buttonClicked()
{
    bool ok = false;
    const QString value = QInputDialog::getText(this, QStringLiteral("Watermark"),
        QStringLiteral("Watermark name:"), QLineEdit::Normal, text(), &ok);
    if (ok) {
        setText(value.trimmed());
        emit editingFinished();
    }
}
