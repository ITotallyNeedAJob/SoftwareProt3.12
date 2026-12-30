#pragma once
#include "qt_common.h"
#include <QtCore/QVector>
class QAbstractButton;
class AccordionWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AccordionWidget(QWidget *parent = Q_NULLPTR);
    virtual ~AccordionWidget();
    void setButtons(const QVector<QAbstractButton *> &buttons, QLabel *label = Q_NULLPTR);
signals:
    void currentChanged(int index);
    void resized();
public slots:
    void setCurrentIndex(int index);
    void onButtonClicked();
private:
    QLabel *m_label;
    QVector<QAbstractButton *> m_buttons;
    int m_currentIndex;
};
