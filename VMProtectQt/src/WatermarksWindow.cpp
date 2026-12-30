#include "WatermarksWindow.h"
#include <QtWidgets/QListWidget>
#include <QtWidgets/QListWidgetItem>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QCompleter>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QMenu>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QProcess>
#include <QtCore/QStringListModel>
namespace {
const int kNodeRole = Qt::UserRole + 1;
}
WatermarksWindow::WatermarksWindow(QWidget * parent)
    : Dialog(parent)
    , m_list(Q_NULLPTR)
    , m_searchEdit(Q_NULLPTR)
    , m_fileEdit(Q_NULLPTR)
    , m_processEdit(Q_NULLPTR)
    , m_statusLabel(Q_NULLPTR)
    , m_processButton(Q_NULLPTR)
    , m_scanButton(Q_NULLPTR)
    , m_completer(Q_NULLPTR)
    , m_currentIndex(-1)
    , m_serial(0)
    , m_scanCount(0)
{
    setWindowTitle(QStringLiteral("Watermarks"));
    m_list = new QListWidget(this);
    m_list->setObjectName(QStringLiteral("watermarkList"));
    m_list->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_list->setContextMenuPolicy(Qt::CustomContextMenu);
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setObjectName(QStringLiteral("watermarkSearch"));
    m_searchEdit->setPlaceholderText(QStringLiteral("Search watermarks..."));
    m_processEdit = new QLineEdit(this);
    m_processEdit->setObjectName(QStringLiteral("processEdit"));
    m_processEdit->setPlaceholderText(QStringLiteral("Process for scan (e.g. testapp.exe)"));
    m_fileEdit = new QLineEdit(this);
    m_fileEdit->setObjectName(QStringLiteral("watermarkFileEdit"));
    m_fileEdit->setPlaceholderText(QStringLiteral("File to scan"));
    m_statusLabel = new QLabel(QStringLiteral("Watermarks: 0"), this);
    m_statusLabel->setObjectName(QStringLiteral("watermarkStatus"));
    QPushButton *addButton = new QPushButton(QStringLiteral("Add"), this);
    QPushButton *delButton = new QPushButton(QStringLiteral("Delete"), this);
    QPushButton *renameButton = new QPushButton(QStringLiteral("Rename"), this);
    QPushButton *blockButton = new QPushButton(QStringLiteral("Block"), this);
    m_scanButton = new QPushButton(QStringLiteral("Scan Folder"), this);
    QPushButton *fileButton = new QPushButton(QStringLiteral("..."), this);
    fileButton->setMaximumWidth(32);
    m_processButton = new QPushButton(QStringLiteral("Run Process"), this);
    QPushButton *okButton = new QPushButton(QStringLiteral("OK"), this);
    QPushButton *cancelButton = new QPushButton(QStringLiteral("Cancel"), this);
    QPushButton *helpButton = new QPushButton(QStringLiteral("Help"), this);
    QHBoxLayout *searchRow = new QHBoxLayout();
    searchRow->addWidget(m_searchEdit, 1);
    searchRow->addWidget(addButton);
    searchRow->addWidget(renameButton);
    searchRow->addWidget(delButton);
    searchRow->addWidget(blockButton);
    QHBoxLayout *fileRow = new QHBoxLayout();
    fileRow->addWidget(m_fileEdit, 1);
    fileRow->addWidget(fileButton);
    fileRow->addWidget(m_processEdit, 1);
    fileRow->addWidget(m_processButton);
    fileRow->addWidget(m_scanButton);
    QHBoxLayout *bottom = new QHBoxLayout();
    bottom->addWidget(m_statusLabel, 1);
    bottom->addWidget(helpButton);
    bottom->addWidget(okButton);
    bottom->addWidget(cancelButton);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(searchRow);
    layout->addWidget(m_list, 1);
    layout->addLayout(fileRow);
    layout->addLayout(bottom);
    m_completer = new QCompleter(QStringList(), this);
    m_completer->setCaseSensitivity(Qt::CaseInsensitive);
    m_processEdit->setCompleter(m_completer);
    rebuildCompleter();
    connect(addButton, SIGNAL(clicked()), this, SLOT(addClicked()));
    connect(delButton, SIGNAL(clicked()), this, SLOT(delClicked()));
    connect(renameButton, SIGNAL(clicked()), this, SLOT(renameClicked()));
    connect(blockButton, SIGNAL(clicked()), this, SLOT(blockClicked()));
    connect(m_searchEdit, SIGNAL(textChanged(QString)), this, SLOT(watermarkSearchChanged()));
    connect(m_list, SIGNAL(currentRowChanged(int)), this, SLOT(watermarkIndexChanged()));
    connect(m_list, SIGNAL(itemDoubleClicked(QListWidgetItem*)), this, SLOT(renameClicked()));
    connect(m_list, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(contextMenuRequested(QPoint)));
    connect(m_list, SIGNAL(itemChanged(QListWidgetItem*)), this, SLOT(watermarkIndexChanged()));
    connect(m_fileEdit, SIGNAL(textChanged(QString)), this, SLOT(processEditChanged()));
    connect(m_processEdit, SIGNAL(textChanged(QString)), this, SLOT(processEditChanged()));
    connect(m_fileEdit, SIGNAL(returnPressed()), this, SLOT(processEditChanged()));
    connect(m_processEdit, SIGNAL(returnPressed()), this, SLOT(processButtonClicked()));
    connect(fileButton, SIGNAL(clicked()), this, SLOT(fileButtonClicked()));
    connect(m_processButton, SIGNAL(clicked()), this, SLOT(processButtonClicked()));
    connect(m_scanButton, SIGNAL(clicked()), this, SLOT(scanButtonClicked()));
    connect(okButton, SIGNAL(clicked()), this, SLOT(okButtonClicked()));
    connect(cancelButton, SIGNAL(clicked()), this, SLOT(reject()));
    connect(helpButton, SIGNAL(clicked()), this, SLOT(helpClicked()));
    processEditChanged();
}
WatermarksWindow::~WatermarksWindow()
{
    for (int i = 0; i < m_nodes.size(); ++i)
        delete m_nodes.at(i);
    m_nodes.clear();
}
void WatermarksWindow::bindWidgets(QListWidget *list, QLineEdit *searchEdit, QLineEdit *fileEdit,
                                   QLineEdit *processEdit, QLabel *statusLabel)
{
    m_list = list;
    m_searchEdit = searchEdit;
    m_fileEdit = fileEdit;
    m_processEdit = processEdit;
    m_statusLabel = statusLabel;
}
QString WatermarksWindow::currentName() const
{
    ProjectNode *node = currentWatermark();
    return node ? node->name() : QString();
}
QString WatermarksWindow::statusText() const
{
    return m_statusLabel ? m_statusLabel->text() : QString();
}
void WatermarksWindow::refreshItem(QListWidgetItem *item, ProjectNode *node)
{
    if (!item || !node)
        return;
    const bool blocked = m_list ? m_list->signalsBlocked() : false;
    if (m_list)
        m_list->blockSignals(true);
    item->setData(kNodeRole, static_cast<qulonglong>(reinterpret_cast<quintptr>(node)));
    item->setText((node->blocked() ? QStringLiteral("[blocked] ") : QString()) + node->name());
    if (m_list)
        m_list->blockSignals(blocked);
}
void WatermarksWindow::rebuildCompleter()
{
    if (!m_completer)
        return;
    m_completer->setModel(new QStringListModel(QStringList()
        << QStringLiteral("VMProtect_Con.exe") << QStringLiteral("VMProtect.exe")
        << QStringLiteral("cmd.exe") << QStringLiteral("testapp.exe"), m_completer));
}
ProjectNode *WatermarksWindow::currentWatermark() const
{
    if (!m_list)
        return Q_NULLPTR;
    QListWidgetItem *item = m_list->currentItem();
    if (!item)
        return Q_NULLPTR;
    const qulonglong raw = item->data(kNodeRole).toULongLong();
    ProjectNode *node = reinterpret_cast<ProjectNode *>(static_cast<quintptr>(raw));
    return m_nodes.contains(node) ? node : Q_NULLPTR;
}
void WatermarksWindow::addClicked()
{
    const QString name = QStringLiteral("Watermark %1").arg(++m_serial);
    ProjectNode *node = new ProjectNode();
    node->setName(name);
    m_nodes.append(node);
    if (m_list) {
        QListWidgetItem *item = new QListWidgetItem(name, m_list);
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        refreshItem(item, node);
        m_list->setCurrentItem(item);
    }
    if (m_statusLabel)
        m_statusLabel->setText(QStringLiteral("Watermarks: %1").arg(m_nodes.size()));
}
void WatermarksWindow::delClicked()
{
    if (!m_list)
        return;
    const int row = m_list->currentRow();
    if (row < 0 || row >= m_nodes.size())
        return;
    ProjectNode *node = m_nodes.takeAt(row);
    delete m_list->takeItem(row);
    delete node;
    if (m_statusLabel)
        m_statusLabel->setText(QStringLiteral("Watermarks: %1").arg(m_nodes.size()));
    m_currentIndex = m_list->currentRow();
}
void WatermarksWindow::renameClicked()
{
    if (!m_list)
        return;
    QListWidgetItem *item = m_list->currentItem();
    if (!item)
        return;
    m_list->editItem(item);
}
void WatermarksWindow::blockClicked()
{
    ProjectNode *node = currentWatermark();
    if (!node || !m_list)
        return;
    node->setBlocked(!node->blocked());
    refreshItem(m_list->currentItem(), node);
}
void WatermarksWindow::watermarkSearchChanged()
{
    if (!m_list)
        return;
    const QString search = m_searchEdit ? m_searchEdit->text().trimmed() : QString();
    for (int i = 0; i < m_list->count(); ++i) {
        QListWidgetItem *item = m_list->item(i);
        item->setHidden(!search.isEmpty() && !item->text().contains(search, Qt::CaseInsensitive));
    }
}
void WatermarksWindow::watermarkIndexChanged()
{
    if (!m_list)
        return;
    m_currentIndex = m_list->currentRow();
    QListWidgetItem *item = m_list->currentItem();
    if (item) {
        const qulonglong raw = item->data(kNodeRole).toULongLong();
        ProjectNode *node = reinterpret_cast<ProjectNode *>(static_cast<quintptr>(raw));
        if (node) {
            QString name = item->text();
            if (name.startsWith(QStringLiteral("[blocked] ")))
                name = name.mid(10);
            if (node->name() != name)
                node->setName(name);
        }
    }
}
void WatermarksWindow::itemDoubleClicked(const QModelIndex & index)
{
    Q_UNUSED(index);
    renameClicked();
}
void WatermarksWindow::okButtonClicked()
{
    if (currentWatermark() != Q_NULLPTR) {
        accept();
        return;
    }
    if (m_statusLabel)
        m_statusLabel->setText(QStringLiteral("Select a watermark first"));
}
void WatermarksWindow::scanButtonClicked()
{
    if (!m_list)
        return;
    QString target = m_fileEdit ? m_fileEdit->text().trimmed() : QString();
    QDir dir = target.isEmpty() ? QDir::current() : QDir(QFileInfo(target).absolutePath());
    const QStringList files = dir.entryList(QStringList() << QStringLiteral("*.exe") << QStringLiteral("*.dll") << QStringLiteral("*.sys"), QDir::Files);
    m_scanCount = files.size();
    if (m_statusLabel)
        m_statusLabel->setText(QStringLiteral("Scanned %1 file(s) in %2").arg(m_scanCount).arg(dir.absolutePath()));
}
void WatermarksWindow::watermarkNodeUpdated(ProjectNode* node)
{
    if (!node || !m_list)
        return;
    for (int i = 0; i < m_list->count(); ++i) {
        QListWidgetItem *item = m_list->item(i);
        const qulonglong raw = item->data(kNodeRole).toULongLong();
        if (reinterpret_cast<ProjectNode *>(static_cast<quintptr>(raw)) == node) {
            refreshItem(item, node);
            break;
        }
    }
}
void WatermarksWindow::watermarkNodeRemoved(ProjectNode* node)
{
    if (!node)
        return;
    const int index = m_nodes.indexOf(node);
    if (index < 0)
        return;
    m_nodes.remove(index);
    if (m_list) {
        for (int i = 0; i < m_list->count(); ++i) {
            QListWidgetItem *item = m_list->item(i);
            const qulonglong raw = item->data(kNodeRole).toULongLong();
            if (reinterpret_cast<ProjectNode *>(static_cast<quintptr>(raw)) == node) {
                delete m_list->takeItem(i);
                break;
            }
        }
    }
    delete node;
    if (m_statusLabel)
        m_statusLabel->setText(QStringLiteral("Watermarks: %1").arg(m_nodes.size()));
}
void WatermarksWindow::fileButtonClicked()
{
    const QString file = QFileDialog::getOpenFileName(this, QStringLiteral("Select File"), QString(),
        QStringLiteral("Executable files (*.exe *.dll *.sys);;All files (*)"));
    if (!file.isEmpty() && m_fileEdit)
        m_fileEdit->setText(file);
}
void WatermarksWindow::processButtonClicked()
{
    const QString process = m_processEdit ? m_processEdit->text().trimmed() : QString();
    const QString file = m_fileEdit ? m_fileEdit->text().trimmed() : QString();
    if (process.isEmpty()) {
        if (m_statusLabel)
            m_statusLabel->setText(QStringLiteral("Process is not specified"));
        return;
    }
    const QStringList args = file.isEmpty() ? QStringList() : (QStringList() << file);
    const bool started = QProcess::startDetached(process, args, file.isEmpty() ? QDir::currentPath() : QFileInfo(file).absolutePath());
    if (m_statusLabel)
        m_statusLabel->setText(started ? QStringLiteral("Started %1").arg(process)
                                       : QStringLiteral("Failed to start %1").arg(process));
}
void WatermarksWindow::processEditDropDown()
{
    rebuildCompleter();
    if (m_processEdit && m_completer)
        m_completer->complete();
}
void WatermarksWindow::processEditChanged()
{
    const bool hasProcess = m_processEdit && !m_processEdit->text().trimmed().isEmpty();
    const bool hasFile = m_fileEdit && !m_fileEdit->text().trimmed().isEmpty();
    if (m_processButton)
        m_processButton->setEnabled(hasProcess);
    if (m_scanButton)
        m_scanButton->setEnabled(true);
    if (m_statusLabel && hasProcess && hasFile)
        m_statusLabel->setText(QStringLiteral("Ready: %1 %2").arg(m_processEdit->text().trimmed()).arg(m_fileEdit->text().trimmed()));
}
void WatermarksWindow::contextMenuRequested(const QPoint & p)
{
    if (!m_list || m_list->count() == 0)
        return;
    QMenu menu(this);
    menu.addAction(QStringLiteral("Add"), this, SLOT(addClicked()));
    menu.addAction(QStringLiteral("Rename"), this, SLOT(renameClicked()));
    menu.addAction(QStringLiteral("Delete"), this, SLOT(delClicked()));
    menu.addAction(QStringLiteral("Block"), this, SLOT(blockClicked()));
    menu.exec(m_list->viewport()->mapToGlobal(p));
}
void WatermarksWindow::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
