#pragma once
#include "qt_common.h"
#include <QtWidgets/QPushButton>
class FindWidget : public QFrame
{
    Q_OBJECT
public:
    explicit FindWidget(QWidget *parent = Q_NULLPTR);
    virtual ~FindWidget();
    void bindWidgets(QLineEdit *edit, QPushButton *next, QPushButton *prev);
signals:
    void findNext();
    void findPrevious();
    void escapePressed();
    void find(const QString & text, bool forward, bool incremental);
public slots:
    void updateButtons();
    void textChanged(const QString & text);
private:
    QLineEdit *m_edit;
    QPushButton *m_nextButton;
    QPushButton *m_prevButton;
};
