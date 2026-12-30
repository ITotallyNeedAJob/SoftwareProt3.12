#include "FindWidget.h"
FindWidget::FindWidget(QWidget * parent)
    : QFrame(parent)
    , m_edit(Q_NULLPTR)
    , m_nextButton(Q_NULLPTR)
    , m_prevButton(Q_NULLPTR)
{
}
FindWidget::~FindWidget()
{
}
void FindWidget::bindWidgets(QLineEdit *edit, QPushButton *next, QPushButton *prev)
{
    m_edit = edit;
    m_nextButton = next;
    m_prevButton = prev;
}
void FindWidget::updateButtons()
{
    const bool hasText = m_edit && !m_edit->text().isEmpty();
    if (m_nextButton)
        m_nextButton->setEnabled(hasText);
    if (m_prevButton)
        m_prevButton->setEnabled(hasText);
}
void FindWidget::textChanged(const QString & text)
{
    emit find(text, true, true);
}
