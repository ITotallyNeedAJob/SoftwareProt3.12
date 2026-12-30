#include "BinEditor.h"
#include <QtGui/QPainter>
#include <QtGui/QPaintEvent>
#include <QtGui/QClipboard>
#include <QtGui/QFontDatabase>
#include <QtCore/QMimeData>
#include <QtCore/QStringList>
BinEditor::BinEditor(QWidget * parent)
    : QAbstractScrollArea(parent)
    , m_selectionStart(-1)
    , m_selectionEnd(-1)
{
    viewport()->setCursor(Qt::IBeamCursor);
    QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    font.setPointSize(9);
    viewport()->setFont(font);
}
BinEditor::~BinEditor()
{
}
void BinEditor::setData(const QByteArray &data)
{
    m_data = data;
    m_undo.clear();
    m_redo.clear();
    m_selectionStart = -1;
    m_selectionEnd = -1;
    viewport()->update();
}
void BinEditor::pushUndo()
{
    m_undo.append(m_data);
    m_redo.clear();
}
void BinEditor::selectAll()
{
    if (m_data.isEmpty()) {
        m_selectionStart = -1;
        m_selectionEnd = -1;
    } else {
        m_selectionStart = 0;
        m_selectionEnd = m_data.size();
    }
    viewport()->update();
}
QString BinEditor::selectionText() const
{
    if (!hasSelection())
        return QString();
    const QByteArray slice = m_data.mid(m_selectionStart, m_selectionEnd - m_selectionStart);
    return QString::fromLatin1(slice.toHex());
}
void BinEditor::copy()
{
    QClipboard *clipboard = QApplication::clipboard();
    if (!clipboard || !hasSelection())
        return;
    clipboard->setText(selectionText(), QClipboard::Clipboard);
}
void BinEditor::cut()
{
    if (!hasSelection())
        return;
    copy();
    deleteSelection();
}
bool BinEditor::deleteSelection()
{
    if (!hasSelection())
        return false;
    pushUndo();
    m_data.remove(m_selectionStart, m_selectionEnd - m_selectionStart);
    m_selectionEnd = m_selectionStart;
    m_selectionStart = -1;
    viewport()->update();
    emit dataChanged();
    return true;
}
void BinEditor::paste()
{
    QClipboard *clipboard = QApplication::clipboard();
    if (!clipboard)
        return;
    const QString text = clipboard->text().trimmed();
    if (text.isEmpty())
        return;
    QString hex;
    for (int i = 0; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if ((c >= QLatin1Char('0') && c <= QLatin1Char('9'))
            || (c >= QLatin1Char('a') && c <= QLatin1Char('f'))
            || (c >= QLatin1Char('A') && c <= QLatin1Char('F')))
            hex.append(c);
    }
    if (hex.size() < 2 || (hex.size() % 2) != 0)
        return;
    const QByteArray bytes = QByteArray::fromHex(hex.toLatin1());
    if (bytes.isEmpty())
        return;
    pushUndo();
    const int at = (m_selectionStart >= 0 && m_selectionStart <= m_data.size()) ? m_selectionStart : m_data.size();
    if (hasSelection())
        m_data.remove(m_selectionStart, m_selectionEnd - m_selectionStart);
    m_data.insert(at, bytes);
    m_selectionStart = at;
    m_selectionEnd = at + bytes.size();
    viewport()->update();
    emit dataChanged();
}
void BinEditor::undo()
{
    if (m_undo.isEmpty())
        return;
    m_redo.append(m_data);
    m_data = m_undo.takeLast();
    m_selectionStart = -1;
    m_selectionEnd = -1;
    viewport()->update();
    emit dataChanged();
}
void BinEditor::redo()
{
    if (m_redo.isEmpty())
        return;
    m_undo.append(m_data);
    m_data = m_redo.takeLast();
    m_selectionStart = -1;
    m_selectionEnd = -1;
    viewport()->update();
    emit dataChanged();
}
void BinEditor::paintEvent(QPaintEvent *event)
{
    QPainter painter(viewport());
    painter.fillRect(event->rect(), palette().base());
    painter.setFont(viewport()->font());
    const QFontMetrics metrics(viewport()->font());
    const int lineHeight = metrics.height() + 2;
    const int bytesPerLine = 16;
    const int rows = (m_data.size() + bytesPerLine - 1) / bytesPerLine;
    const int firstRow = qMax(0, event->rect().top() / lineHeight);
    const int lastRow = qMin(rows - 1, event->rect().bottom() / lineHeight);
    for (int row = firstRow; row <= lastRow; ++row) {
        const int offset = row * bytesPerLine;
        QString hexPart;
        QString asciiPart;
        for (int i = 0; i < bytesPerLine; ++i) {
            const int pos = offset + i;
            if (pos < m_data.size()) {
                const unsigned char b = static_cast<unsigned char>(m_data.at(pos));
                hexPart += QStringLiteral("%1 ").arg(b, 2, 16, QLatin1Char('0'));
                asciiPart += (b >= 0x20 && b < 0x7f) ? QLatin1Char(b) : QLatin1Char('.');
            } else {
                hexPart += QStringLiteral("   ");
                asciiPart += QLatin1Char(' ');
            }
        }
        const QString line = QStringLiteral("%1  %2 %3")
            .arg(offset, 8, 16, QLatin1Char('0')).arg(hexPart).arg(asciiPart);
        const int y = row * lineHeight + metrics.ascent() + 2;
        if (hasSelection() && offset < m_selectionEnd && offset + bytesPerLine > m_selectionStart) {
            const int selStart = qMax(offset, m_selectionStart) - offset;
            const int selEnd = qMin(offset + bytesPerLine, m_selectionEnd) - offset;
            const int prefixWidth = metrics.width(QStringLiteral("00000000  "));
            const int startX = prefixWidth + metrics.width(hexPart.left(selStart * 3));
            const int endX = prefixWidth + metrics.width(hexPart.left(selEnd * 3));
            painter.fillRect(startX, y - metrics.ascent(), endX - startX, lineHeight, palette().highlight());
        }
        painter.setPen(palette().text().color());
        painter.drawText(4, y, line);
    }
}
