#include "ScriptEdit.h"
namespace {
const unsigned int kSciUndo  = 2176;
const unsigned int kSciRedo  = 2011;
const unsigned int kSciCut   = 2177;
const unsigned int kSciCopy  = 2178;
const unsigned int kSciPaste = 2179;
}
ScriptEdit::ScriptEdit(QWidget * parent)
    : Scintilla::ScintillaEditBase(parent)
{
    if (textEdit()) {
        textEdit()->setObjectName(QStringLiteral("scriptTextEdit"));
        connect(textEdit(), SIGNAL(textChanged()), this, SIGNAL(updateUI()));
    }
}
ScriptEdit::~ScriptEdit()
{
}
void ScriptEdit::undo()
{
    send(kSciUndo, 0, 0);
}
void ScriptEdit::redo()
{
    send(kSciRedo, 0, 0);
}
void ScriptEdit::copy()
{
    send(kSciCopy, 0, 0);
}
void ScriptEdit::cut()
{
    send(kSciCut, 0, 0);
}
void ScriptEdit::paste()
{
    send(kSciPaste, 0, 0);
}
