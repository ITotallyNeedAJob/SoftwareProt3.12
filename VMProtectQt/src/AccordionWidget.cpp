#include "AccordionWidget.h"
AccordionWidget::AccordionWidget(QWidget * parent)
    : QWidget(parent)
    , m_label(Q_NULLPTR)
    , m_currentIndex(-1)
{
}
AccordionWidget::~AccordionWidget()
{
}
void AccordionWidget::setButtons(const QVector<QAbstractButton *> &buttons, QLabel *label)
{
    m_buttons = buttons;
    m_label = label;
}
void AccordionWidget::setCurrentIndex(int index)
{
    if (index < -1 || index >= m_buttons.size())
        return;
    if (index == m_currentIndex)
        return;
    m_currentIndex = index;
    for (int i = 0; i < m_buttons.size(); ++i) {
        QAbstractButton *button = m_buttons.at(i);
        if (button)
            button->setChecked(i == m_currentIndex);
    }
    if (m_label) {
        if (m_currentIndex >= 0)
            m_label->setNum(m_currentIndex);
        else
            m_label->clear();
    }
    update();
    emit currentChanged(m_currentIndex);
}
void AccordionWidget::onButtonClicked()
{
    QAbstractButton *button = qobject_cast<QAbstractButton *>(sender());
    if (!button)
        return;
    const int index = m_buttons.indexOf(button);
    if (index < 0)
        return;
    if (m_currentIndex != index)
        setCurrentIndex(index);
    else
        button->setChecked(true);
}
