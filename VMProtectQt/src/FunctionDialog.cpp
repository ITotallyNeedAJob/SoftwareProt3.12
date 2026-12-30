#include "FunctionDialog.h"
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QTreeWidgetItemIterator>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
FunctionDialog::FunctionDialog(QWidget * parent)
    : Dialog(parent)
    , m_filterEdit(Q_NULLPTR)
    , m_functionsTree(Q_NULLPTR)
    , m_compilationCombo(Q_NULLPTR)
    , m_sections(Q_NULLPTR)
    , m_okButton(Q_NULLPTR)
    , m_section(0)
    , m_compilationType(0)
{
    setWindowTitle(QStringLiteral("Functions"));
    m_filterEdit = new QLineEdit(this);
    m_filterEdit->setObjectName(QStringLiteral("functionsFilter"));
    m_filterEdit->setPlaceholderText(QStringLiteral("Filter functions..."));
    m_functionsTree = new QTreeWidget(this);
    m_functionsTree->setObjectName(QStringLiteral("functionsTree"));
    m_functionsTree->setHeaderLabels(QStringList() << QStringLiteral("Address") << QStringLiteral("Name"));
    m_compilationCombo = new QComboBox(this);
    m_compilationCombo->setObjectName(QStringLiteral("compilationType"));
    m_compilationCombo->addItems(QStringList() << QStringLiteral("Virtualization")
        << QStringLiteral("Mutation") << QStringLiteral("Ultra") << QStringLiteral("None"));
    m_sections = new QStackedWidget(this);
    m_sections->addWidget(new QLabel(QStringLiteral("Functions"), this));
    m_sections->addWidget(new QLabel(QStringLiteral("Compilation"), this));
    QPushButton *okButton = new QPushButton(QStringLiteral("OK"), this);
    QPushButton *cancelButton = new QPushButton(QStringLiteral("Cancel"), this);
    QHBoxLayout *bottom = new QHBoxLayout();
    bottom->addWidget(m_compilationCombo);
    bottom->addStretch(1);
    bottom->addWidget(okButton);
    bottom->addWidget(cancelButton);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_filterEdit);
    layout->addWidget(m_functionsTree, 1);
    layout->addWidget(m_sections, 1);
    layout->addLayout(bottom);
    bindWidgets(m_filterEdit, m_functionsTree, m_compilationCombo, m_sections, okButton);
    connect(m_filterEdit, SIGNAL(textChanged(QString)), this, SLOT(functionsFilterChanged()));
    connect(m_compilationCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(compilationTypeChanged(int)));
    connect(m_functionsTree, &QTreeWidget::itemSelectionChanged, this, [this]() {
        functionsTreeSelectionChanged(QItemSelection(), QItemSelection());
    });
    connect(okButton, SIGNAL(clicked()), this, SLOT(okButtonClicked()));
    connect(cancelButton, SIGNAL(clicked()), this, SLOT(reject()));
    functionsTreeSelectionChanged(QItemSelection(), QItemSelection());
}
FunctionDialog::~FunctionDialog()
{
}
void FunctionDialog::bindWidgets(QLineEdit *filterEdit, QTreeWidget *functionsTree,
                                 QComboBox *compilationCombo, QStackedWidget *sections,
                                 QAbstractButton *okButton)
{
    m_filterEdit = filterEdit;
    m_functionsTree = functionsTree;
    m_compilationCombo = compilationCombo;
    m_sections = sections;
    m_okButton = okButton;
}
QString FunctionDialog::filterText() const
{
    return m_filterEdit ? m_filterEdit->text().trimmed() : QString();
}
void FunctionDialog::okButtonClicked()
{
    if (!m_functionsTree || m_functionsTree->topLevelItemCount() == 0
        || m_functionsTree->currentItem() != Q_NULLPTR)
        accept();
}
void FunctionDialog::functionsTreeSelectionChanged(const QItemSelection & selected, const QItemSelection & deselected)
{
    Q_UNUSED(deselected);
    if (m_okButton)
        m_okButton->setEnabled(!selected.isEmpty() || (m_functionsTree && m_functionsTree->topLevelItemCount() == 0));
}
void FunctionDialog::functionsFilterChanged()
{
    if (!m_functionsTree)
        return;
    const QString filter = filterText();
    QTreeWidgetItemIterator it(m_functionsTree);
    while (*it) {
        const bool match = filter.isEmpty()
            || (*it)->text(0).contains(filter, Qt::CaseInsensitive)
            || (*it)->text(1).contains(filter, Qt::CaseInsensitive);
        (*it)->setHidden(!match);
        ++it;
    }
}
void FunctionDialog::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
void FunctionDialog::sectionClicked(int index)
{
    if (index < 0)
        return;
    m_section = index;
    if (m_sections)
        m_sections->setCurrentIndex(qMin(index, m_sections->count() - 1));
}
void FunctionDialog::compilationTypeChanged(int value)
{
    if (value < 0)
        return;
    m_compilationType = value;
    if (m_functionsTree && m_functionsTree->currentItem())
        m_functionsTree->currentItem()->setText(1, m_compilationCombo ? m_compilationCombo->itemText(value) : QString());
}
