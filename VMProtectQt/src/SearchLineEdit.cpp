#include "SearchLineEdit.h"
#include <QtGui/QIcon>
SearchLineEdit::SearchLineEdit(QWidget * parent)
    : ButtonLineEdit(parent)
    , m_button(Q_NULLPTR)
{
}
SearchLineEdit::~SearchLineEdit()
{
}
void SearchLineEdit::bindButton(QAbstractButton *button)
{
    m_button = button;
    updateButton(text());
}
void SearchLineEdit::buttonClicked()
{
    if (!text().isEmpty()) {
        clear();
        updateButton(text());
        return;
    }
    updateButton(text());
    emit editingFinished();
}
void SearchLineEdit::updateButton(const QString & text)
{
    if (!m_button)
        return;
    const QString path = text.isEmpty() ? QStringLiteral(":/images/search.png")
                                        : QStringLiteral(":/images/cancel.png");
    m_button->setIcon(QIcon(path));
}
