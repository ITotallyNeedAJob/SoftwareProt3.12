#include "FileNameEdit.h"
#include <QtWidgets/QFileDialog>
FileNameEdit::FileNameEdit(QWidget * parent)
    : ButtonLineEdit(parent)
{
}
FileNameEdit::~FileNameEdit()
{
}
void FileNameEdit::buttonClicked()
{
    const QString start = text().isEmpty() ? QString() : text();
    const QString file = QFileDialog::getOpenFileName(this, QStringLiteral("Select File"), start,
        QStringLiteral("Executable files (*.exe *.dll *.sys);;All files (*)"));
    if (file.isEmpty())
        return;
    setText(file);
    emit fileOpened(file);
}
