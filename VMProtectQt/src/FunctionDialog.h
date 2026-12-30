#pragma once
#include "qt_common.h"
#include "Dialog.h"
class QTreeWidget;
class QComboBox;
class QLineEdit;
class QStackedWidget;
class FunctionDialog : public Dialog
{
    Q_OBJECT
public:
    explicit FunctionDialog(QWidget *parent = Q_NULLPTR);
    virtual ~FunctionDialog();
    void bindWidgets(QLineEdit *filterEdit, QTreeWidget *functionsTree,
                     QComboBox *compilationCombo, QStackedWidget *sections,
                     QAbstractButton *okButton);
    int section() const { return m_section; }
    int compilationType() const { return m_compilationType; }
    QString filterText() const;
public slots:
    void okButtonClicked();
    void functionsTreeSelectionChanged(const QItemSelection & selected, const QItemSelection & deselected);
    void functionsFilterChanged();
    void helpClicked();
    void sectionClicked(int index);
    void compilationTypeChanged(int value);
private:
    QLineEdit *m_filterEdit;
    QTreeWidget *m_functionsTree;
    QComboBox *m_compilationCombo;
    QStackedWidget *m_sections;
    QAbstractButton *m_okButton;
    int m_section;
    int m_compilationType;
};
