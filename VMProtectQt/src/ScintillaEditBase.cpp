#include "ScintillaEditBase.h"
#include <QtWidgets/QVBoxLayout>
#include <QtGui/QResizeEvent>
#include <QtGui/QFontDatabase>
#include <QtGui/QTextCursor>
#include <QtGui/QTextBlock>
#include <QtGui/QTextDocument>
#include <QtCore/QByteArray>
#include <cstring>
namespace Scintilla {
namespace {
const unsigned int kSciRedo = 2011;
const unsigned int kSciSelectAll = 2013;
const unsigned int kSciSetSavePoint = 2014;
const unsigned int kSciGetLength = 2006;
const unsigned int kSciGetCharAt = 2007;
const unsigned int kSciGetCurrentPos = 2008;
const unsigned int kSciGetEndStyled = 2128;
const unsigned int kSciGetModify = 2159;
const unsigned int kSciUndo = 2176;
const unsigned int kSciCut = 2177;
const unsigned int kSciCopy = 2178;
const unsigned int kSciPaste = 2179;
const unsigned int kSciClear = 2180;
const unsigned int kSciSetText = 2181;
const unsigned int kSciGetText = 2182;
const unsigned int kSciReplaceSel = 2170;
const unsigned int kSciGotoPos = 2024;
const unsigned int kSciGetLineCount = 2154;
const unsigned int kSciGetLineEndPosition = 2136;
const unsigned int kSciLineFromPosition = 2166;
const unsigned int kSciGetColumn = 2129;
const unsigned int kSciGetSelectionStart = 2141;
const unsigned int kSciGetSelectionEnd = 2143;
const unsigned int kSciDocumentStart = 2000;
const unsigned int kSciDocumentEnd = 2001;
const unsigned int kSciSetSel = 2160;
const unsigned int kSciEmptyUndoBuffer = 2175;
}
ScintillaEditBase::ScintillaEditBase(QWidget *parent)
    : QAbstractScrollArea(parent)
    , m_edit(new QPlainTextEdit(viewport()))
{
    m_edit->setObjectName(QStringLiteral("scintillaTextEdit"));
    m_edit->setFrameShape(QFrame::NoFrame);
    m_edit->setLineWrapMode(QPlainTextEdit::NoWrap);
    m_edit->setTabStopWidth(32);
    QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    font.setPointSize(10);
    m_edit->setFont(font);
    QVBoxLayout *layout = new QVBoxLayout(viewport());
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_edit);
    setFocusProxy(m_edit);
    setFocusPolicy(Qt::StrongFocus);
}
ScintillaEditBase::~ScintillaEditBase()
{
}
QString ScintillaEditBase::text() const
{
    return m_edit ? m_edit->toPlainText() : QString();
}
void ScintillaEditBase::setText(const QString &text)
{
    if (m_edit)
        m_edit->setPlainText(text);
}
bool ScintillaEditBase::isModified() const
{
    return m_edit ? m_edit->document()->isModified() : false;
}
void ScintillaEditBase::setSavePoint()
{
    if (m_edit)
        m_edit->document()->setModified(false);
}
void ScintillaEditBase::resizeEvent(QResizeEvent *event)
{
    QAbstractScrollArea::resizeEvent(event);
    if (viewport())
        viewport()->setGeometry(contentsRect());
}
long ScintillaEditBase::send(unsigned int msg, quintptr wParam, qintptr lParam)
{
    if (!m_edit)
        return 0;
    const bool hasTextArg = (msg == kSciSetText || msg == kSciReplaceSel);
    const char *arg = (hasTextArg && lParam != 0)
                          ? reinterpret_cast<const char *>(lParam)
                          : nullptr;
    switch (msg) {
    case kSciUndo:
        m_edit->undo();
        return 0;
    case kSciRedo:
        m_edit->redo();
        return 0;
    case kSciCut:
        m_edit->cut();
        return 0;
    case kSciCopy:
        m_edit->copy();
        return 0;
    case kSciPaste:
        m_edit->paste();
        return 0;
    case kSciSelectAll:
        m_edit->selectAll();
        return 0;
    case kSciClear:
        m_edit->clear();
        return 0;
    case kSciSetText:
        m_edit->setPlainText(arg ? QString::fromUtf8(arg) : QString());
        return 0;
    case kSciGetText: {
        const QByteArray bytes = m_edit->toPlainText().toUtf8();
        const long length = static_cast<long>(bytes.size());
        if (lParam != 0) {
            char *dest = reinterpret_cast<char *>(static_cast<quintptr>(lParam));
            const long capacity = static_cast<long>(wParam);
            if (capacity > 0) {
                const long copy = (length < capacity - 1) ? length : capacity - 1;
                if (copy > 0)
                    std::memcpy(dest, bytes.constData(), static_cast<std::size_t>(copy));
                dest[copy] = '\0';
            }
        }
        return length;
    }
    case kSciGetLength:
        return static_cast<long>(m_edit->toPlainText().toUtf8().size());
    case kSciGetModify:
        return m_edit->document()->isModified() ? 1L : 0L;
    case kSciSetSavePoint:
        m_edit->document()->setModified(false);
        return 0;
    case kSciGetCurrentPos:
        return static_cast<long>(m_edit->textCursor().position());
    case kSciReplaceSel: {
        const QString replacement = arg ? QString::fromUtf8(arg) : QString();
        QTextCursor cursor = m_edit->textCursor();
        if (cursor.hasSelection())
            cursor.insertText(replacement);
        else
            cursor.insertText(replacement);
        m_edit->setTextCursor(cursor);
        return 0;
    }
    case kSciGotoPos: {
        QTextCursor cursor = m_edit->textCursor();
        const int pos = static_cast<int>(wParam);
        cursor.setPosition(qBound(0, pos, m_edit->toPlainText().size()));
        m_edit->setTextCursor(cursor);
        return 0;
    }
    case kSciGetCharAt: {
        const int pos = static_cast<int>(wParam);
        const QString t = m_edit->toPlainText();
        return (pos >= 0 && pos < t.size()) ? static_cast<long>(t.at(pos).unicode()) : 0L;
    }
    case kSciGetLineCount:
        return static_cast<long>(m_edit->blockCount());
    case kSciLineFromPosition:
        return static_cast<long>(m_edit->document()->findBlock(static_cast<int>(wParam)).blockNumber());
    case kSciGetLineEndPosition: {
        const QTextBlock block = m_edit->document()->findBlockByNumber(static_cast<int>(wParam));
        return block.isValid() ? static_cast<long>(block.position() + block.length() - 1) : -1L;
    }
    case kSciGetColumn: {
        const QTextBlock block = m_edit->document()->findBlock(static_cast<int>(wParam));
        return block.isValid() ? static_cast<long>(static_cast<int>(wParam) - block.position()) : 0L;
    }
    case kSciGetSelectionStart:
        return static_cast<long>(m_edit->textCursor().selectionStart());
    case kSciGetSelectionEnd:
        return static_cast<long>(m_edit->textCursor().selectionEnd());
    case kSciDocumentStart:
        return 0;
    case kSciDocumentEnd:
        return static_cast<long>(m_edit->toPlainText().size());
    case kSciSetSel: {
        QTextCursor cursor = m_edit->textCursor();
        const int anchor = static_cast<int>(wParam);
        const int pos = static_cast<int>(lParam);
        const int size = m_edit->toPlainText().size();
        cursor.setPosition(qBound(0, anchor, size));
        cursor.setPosition(qBound(0, pos, size), QTextCursor::KeepAnchor);
        m_edit->setTextCursor(cursor);
        return 0;
    }
    case kSciEmptyUndoBuffer:
        m_edit->document()->clearUndoRedoStacks();
        return 0;
    case kSciGetEndStyled:
        return 0;
    default:
        return 0;
    }
}
}
