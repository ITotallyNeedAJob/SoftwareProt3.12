#pragma once
#include "qt_common.h"
#include <QtCore/QByteArray>
#include <QtCore/QVector>
class BinEditor : public QAbstractScrollArea
{
    Q_OBJECT
public:
    explicit BinEditor(QWidget *parent = Q_NULLPTR);
    virtual ~BinEditor();
    void setData(const QByteArray &data);
    QByteArray data() const { return m_data; }
    int selectionStart() const { return m_selectionStart; }
    int selectionEnd() const { return m_selectionEnd; }
    bool hasSelection() const { return m_selectionStart >= 0 && m_selectionEnd > m_selectionStart; }
    bool canUndo() const { return !m_undo.isEmpty(); }
    bool canRedo() const { return !m_redo.isEmpty(); }
signals:
    void dataChanged();
public slots:
    void selectAll();
    void copy();
    void cut();
    bool deleteSelection();
    void paste();
    void undo();
    void redo();
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    void pushUndo();
    QString selectionText() const;
    QByteArray m_data;
    QVector<QByteArray> m_undo;
    QVector<QByteArray> m_redo;
    int m_selectionStart;
    int m_selectionEnd;
};
