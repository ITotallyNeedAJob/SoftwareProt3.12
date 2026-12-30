#pragma once
#include "qt_common.h"
#include "ScintillaEditBase.h"
class ScriptEdit : public Scintilla::ScintillaEditBase
{
    Q_OBJECT
public:
    explicit ScriptEdit(QWidget *parent = Q_NULLPTR);
    virtual ~ScriptEdit();
signals:
    void updateUI();
public slots:
    void undo();
    void redo();
    void copy();
    void cut();
    void paste();
};
