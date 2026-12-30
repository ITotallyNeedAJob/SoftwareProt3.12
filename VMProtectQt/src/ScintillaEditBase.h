#pragma once
#include "qt_common.h"
#include <QtWidgets/QPlainTextEdit>
namespace Scintilla {
class ScintillaEditBase : public QAbstractScrollArea
{
    Q_OBJECT
public:
    explicit ScintillaEditBase(QWidget *parent = Q_NULLPTR);
    virtual ~ScintillaEditBase();
    virtual long send(unsigned int msg, quintptr wParam, qintptr lParam);
    QPlainTextEdit *textEdit() const { return m_edit; }
    QString text() const;
    void setText(const QString &text);
    bool isModified() const;
    void setSavePoint();
protected:
    void resizeEvent(QResizeEvent *event) override;
private:
    QPlainTextEdit *m_edit;
};
}
