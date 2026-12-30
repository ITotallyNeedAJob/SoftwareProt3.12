#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincrypt.h>
#endif
#include "MainWindow.h"
#include "theme_win.h"
#include "vmp_core_targets.h"
#include "AboutDialog.h"
#include "SettingsDialog.h"
#include "StackDecoder.h"
#include "WatermarksWindow.h"
#include "TemplatesWindow.h"
#include "ExportKeyPairDialog.h"
#include "ImportLicenseDialog.h"
#include "ScriptEdit.h"
#include "messages_data.hpp"
#include "pe_protect.hpp"
#include "protect_stages.hpp"
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QMenu>
#include <QtWidgets/QAction>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QTreeWidgetItemIterator>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QInputDialog>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtGui/QClipboard>
#include <QtGui/QTextCursor>
#include <QtGui/QTextBlock>
#include <QtGui/QTextDocument>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QSettings>
#include <QtCore/QProcess>
#include <QtCore/QDateTime>
#include <QtCore/QFile>
#include <QtCore/QUrl>
#include <QtCore/QList>
#include <QtCore/QPair>
#include <cstring>
namespace {
const int kKindRole = Qt::UserRole;
const int kIndexRole = Qt::UserRole + 1;
void setupItem(QTreeWidgetItem *item, int kind, int index)
{
    item->setData(0, kKindRole, kind);
    item->setData(1, kIndexRole, index);
}
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_tabs(Q_NULLPTR)
    , m_projectTree(Q_NULLPTR)
    , m_messagesTable(Q_NULLPTR)
    , m_log(Q_NULLPTR)
    , m_summary(Q_NULLPTR)
    , m_scriptEdit(Q_NULLPTR)
    , m_filterEdit(Q_NULLPTR)
    , m_compileAct(Q_NULLPTR)
    , m_executeAct(Q_NULLPTR)
    , m_executeOriginalAct(Q_NULLPTR)
    , m_executeProtectedAct(Q_NULLPTR)
    , m_saveAct(Q_NULLPTR)
    , m_undoAct(Q_NULLPTR)
    , m_redoAct(Q_NULLPTR)
    , m_cutAct(Q_NULLPTR)
    , m_copyAct(Q_NULLPTR)
    , m_pasteAct(Q_NULLPTR)
    , m_messageCount(0)
    , m_imageCount(0)
    , m_stack(Q_NULLPTR)
    , m_fileChanged(false)
    , m_projectLoaded(false)
    , m_lastCompileOk(0)
{
    m_columnWidths[0] = 0;
    m_columnWidths[1] = 0;
    m_columnWidths[2] = 0;
    setWindowTitle(QStringLiteral("VMProtect Ultimate"));
    resize(1100, 720);
    m_messageCount = MessageTable::count();
    m_imageCount = QDir(QStringLiteral(":/images")).entryList(QDir::Files).size();
    buildUi();
    const QByteArray recent = QSettings().value(QStringLiteral("recentFiles")).toByteArray();
    const QStringList entries = QString::fromUtf8(recent).split(QLatin1Char('\n'), QString::SkipEmptyParts);
    for (int i = 0; i < entries.size(); ++i) {
        if (!entries.at(i).trimmed().isEmpty())
            m_recentFiles.append(entries.at(i));
    }
    statusBar()->showMessage(QStringLiteral("Ready | messages: %1 | images: %2 | stylesheets: 2")
                             .arg(m_messageCount).arg(m_imageCount));
    applyTheme(VmpSettings::instance().systemDark());
    if (m_log) {
        m_log->appendPlainText(QStringLiteral("Message table entries: %1").arg(m_messageCount));
        m_log->appendPlainText(QStringLiteral("qrc image resources: %1").arg(m_imageCount));
        m_log->appendPlainText(QStringLiteral("Project engine: vmpcfg project_config + peprotect pipeline (VMProtect 3.12.0.2903)"));
    }
    refreshEditActions();
}
void MainWindow::buildUi()
{
    QMenu *fileMenu = menuBar()->addMenu(QStringLiteral("&File"));
    QAction *openAct = fileMenu->addAction(QStringLiteral("&Open..."));
    openAct->setShortcut(QKeySequence::Open);
    connect(openAct, SIGNAL(triggered()), this, SLOT(open()));
    m_saveAct = fileMenu->addAction(QStringLiteral("&Save"));
    m_saveAct->setShortcut(QKeySequence::Save);
    connect(m_saveAct, SIGNAL(triggered()), this, SLOT(save()));
    QAction *saveAsAct = fileMenu->addAction(QStringLiteral("Save &As..."));
    connect(saveAsAct, SIGNAL(triggered()), this, SLOT(saveAs()));
    QAction *saveLicAct = fileMenu->addAction(QStringLiteral("Save &Licenses"));
    connect(saveLicAct, SIGNAL(triggered()), this, SLOT(saveLicenses()));
    fileMenu->addSeparator();
    QAction *exportAct = fileMenu->addAction(QStringLiteral("&Export Key Pair..."));
    connect(exportAct, SIGNAL(triggered()), this, SLOT(exportKeyPair()));
    QAction *importAct = fileMenu->addAction(QStringLiteral("&Import License..."));
    connect(importAct, SIGNAL(triggered()), this, SLOT(importLicense()));
    fileMenu->addSeparator();
    QAction *closeAct = fileMenu->addAction(QStringLiteral("&Close"));
    connect(closeAct, SIGNAL(triggered()), this, SLOT(closeFile()));
    QAction *quitAct = fileMenu->addAction(QStringLiteral("E&xit"));
    connect(quitAct, SIGNAL(triggered()), this, SLOT(close()));
    QMenu *editMenu = menuBar()->addMenu(QStringLiteral("&Edit"));
    m_undoAct = editMenu->addAction(QStringLiteral("&Undo"));
    m_undoAct->setShortcut(QKeySequence::Undo);
    connect(m_undoAct, SIGNAL(triggered()), this, SLOT(undo()));
    m_redoAct = editMenu->addAction(QStringLiteral("&Redo"));
    m_redoAct->setShortcut(QKeySequence::Redo);
    connect(m_redoAct, SIGNAL(triggered()), this, SLOT(redo()));
    editMenu->addSeparator();
    m_cutAct = editMenu->addAction(QStringLiteral("Cu&t"));
    m_cutAct->setShortcut(QKeySequence::Cut);
    connect(m_cutAct, SIGNAL(triggered()), this, SLOT(cut()));
    m_copyAct = editMenu->addAction(QStringLiteral("&Copy"));
    m_copyAct->setShortcut(QKeySequence::Copy);
    connect(m_copyAct, SIGNAL(triggered()), this, SLOT(copy()));
    m_pasteAct = editMenu->addAction(QStringLiteral("&Paste"));
    m_pasteAct->setShortcut(QKeySequence::Paste);
    connect(m_pasteAct, SIGNAL(triggered()), this, SLOT(paste()));
    editMenu->addSeparator();
    QAction *searchAct = editMenu->addAction(QStringLiteral("&Find..."));
    searchAct->setShortcut(QKeySequence::Find);
    connect(searchAct, SIGNAL(triggered()), this, SLOT(search()));
    QMenu *projectMenu = menuBar()->addMenu(QStringLiteral("&Project"));
    m_compileAct = projectMenu->addAction(QStringLiteral("&Compile"));
    m_compileAct->setShortcut(QKeySequence(Qt::Key_F7));
    connect(m_compileAct, SIGNAL(triggered()), this, SLOT(compile()));
    m_executeAct = projectMenu->addAction(QStringLiteral("&Execute"));
    m_executeAct->setShortcut(QKeySequence(Qt::Key_F5));
    connect(m_executeAct, SIGNAL(triggered()), this, SLOT(execute()));
    m_executeOriginalAct = projectMenu->addAction(QStringLiteral("Execute &Original"));
    connect(m_executeOriginalAct, SIGNAL(triggered()), this, SLOT(executeOriginal()));
    m_executeProtectedAct = projectMenu->addAction(QStringLiteral("Execute &Protected"));
    connect(m_executeProtectedAct, SIGNAL(triggered()), this, SLOT(executeProtected()));
    projectMenu->addSeparator();
    QAction *addFuncAct = projectMenu->addAction(QStringLiteral("&Add Function..."));
    connect(addFuncAct, SIGNAL(triggered()), this, SLOT(addFunction()));
    QAction *addFolderAct = projectMenu->addAction(QStringLiteral("Add Function &Folder..."));
    connect(addFolderAct, SIGNAL(triggered()), this, SLOT(addFunctionFolder()));
    QAction *renameAct = projectMenu->addAction(QStringLiteral("Re&name..."));
    connect(renameAct, SIGNAL(triggered()), this, SLOT(rename()));
    QAction *delAct = projectMenu->addAction(QStringLiteral("&Delete"));
    connect(delAct, SIGNAL(triggered()), this, SLOT(del()));
    QMenu *toolsMenu = menuBar()->addMenu(QStringLiteral("&Tools"));
    QAction *settingsAct = toolsMenu->addAction(QStringLiteral("&Settings..."));
    connect(settingsAct, SIGNAL(triggered()), this, SLOT(settings()));
    QAction *stackAct = toolsMenu->addAction(QStringLiteral("&Stack Decoder..."));
    connect(stackAct, SIGNAL(triggered()), this, SLOT(stackDecoder()));
    QAction *watermarksAct = toolsMenu->addAction(QStringLiteral("&Watermarks..."));
    connect(watermarksAct, SIGNAL(triggered()), this, SLOT(watermarks()));
    QAction *templatesAct = toolsMenu->addAction(QStringLiteral("&Templates..."));
    connect(templatesAct, SIGNAL(triggered()), this, SLOT(templatesShow()));
    QMenu *helpMenu = menuBar()->addMenu(QStringLiteral("&Help"));
    QAction *homeAct = helpMenu->addAction(QStringLiteral("&Home Page"));
    connect(homeAct, SIGNAL(triggered()), this, SLOT(homePage()));
    QAction *helpAct = helpMenu->addAction(QStringLiteral("User &Manual"));
    connect(helpAct, SIGNAL(triggered()), this, SLOT(help()));
    helpMenu->addSeparator();
    QAction *aboutAct = helpMenu->addAction(QStringLiteral("&About..."));
    connect(aboutAct, SIGNAL(triggered()), this, SLOT(about()));
    QToolBar *toolBar = addToolBar(QStringLiteral("Main"));
    toolBar->setObjectName(QStringLiteral("mainToolBar"));
    toolBar->addAction(openAct);
    toolBar->addAction(m_saveAct);
    toolBar->addSeparator();
    toolBar->addAction(m_compileAct);
    toolBar->addAction(m_executeAct);
    toolBar->addSeparator();
    toolBar->addAction(m_undoAct);
    toolBar->addAction(m_redoAct);
    toolBar->addSeparator();
    toolBar->addAction(settingsAct);
    QSplitter *splitter = new QSplitter(this);
    splitter->setObjectName(QStringLiteral("mainSplitter"));
    QWidget *leftPanel = new QWidget(splitter);
    leftPanel->setObjectName(QStringLiteral("projectPanel"));
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(6, 6, 6, 6);
    m_summary = new QLabel(leftPanel);
    m_summary->setObjectName(QStringLiteral("summaryLabel"));
    m_summary->setText(QStringLiteral("VMProtect Ultimate 3.12.0 (build 2903)\nMessages: %1  Images: %2  Themes: 2")
                       .arg(m_messageCount).arg(m_imageCount));
    leftLayout->addWidget(m_summary);
    m_filterEdit = new QLineEdit(leftPanel);
    m_filterEdit->setObjectName(QStringLiteral("projectFilter"));
    m_filterEdit->setPlaceholderText(QStringLiteral("Filter project..."));
    leftLayout->addWidget(m_filterEdit);
    m_projectTree = new QTreeWidget(leftPanel);
    m_projectTree->setObjectName(QStringLiteral("projectTree"));
    m_projectTree->setHeaderLabels(QStringList() << QStringLiteral("Name") << QStringLiteral("Value"));
    m_projectTree->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    leftLayout->addWidget(m_projectTree, 1);
    m_tabs = new QTabWidget(splitter);
    m_tabs->setObjectName(QStringLiteral("mainTabs"));
    m_scriptEdit = new ScriptEdit(m_tabs);
    m_scriptEdit->setObjectName(QStringLiteral("scriptEdit"));
    m_scriptEdit->setMinimumHeight(160);
    m_tabs->addTab(m_scriptEdit, QStringLiteral("Script"));
    m_messagesTable = new QTableWidget(m_tabs);
    m_messagesTable->setObjectName(QStringLiteral("messagesTable"));
    m_messagesTable->setColumnCount(2);
    m_messagesTable->setHorizontalHeaderLabels(QStringList() << QStringLiteral("Key") << QStringLiteral("Value"));
    const MessageEntry *entries = MessageTable::entries();
    m_messagesTable->setRowCount(MessageTable::count());
    for (int i = 0; i < MessageTable::count(); ++i) {
        m_messagesTable->setItem(i, 0, new QTableWidgetItem(QString::fromUtf8(entries[i].key)));
        m_messagesTable->setItem(i, 1, new QTableWidgetItem(QString::fromUtf8(entries[i].value)));
    }
    m_messagesTable->horizontalHeader()->setStretchLastSection(true);
    m_tabs->addTab(m_messagesTable, QStringLiteral("Messages (%1)").arg(m_messageCount));
    m_log = new QPlainTextEdit(m_tabs);
    m_log->setObjectName(QStringLiteral("logEdit"));
    m_log->setReadOnly(true);
    m_tabs->addTab(m_log, QStringLiteral("Log"));
    splitter->addWidget(leftPanel);
    splitter->addWidget(m_tabs);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 3);
    setCentralWidget(splitter);
    connect(m_projectTree->header(), SIGNAL(sectionResized(int,int,int)), this, SLOT(columnResized(int,int,int)));
    connect(m_projectTree, SIGNAL(itemChanged(QTreeWidgetItem*,int)), this, SLOT(projectItemChanged()));
    connect(m_projectTree, SIGNAL(itemSelectionChanged()), this, SLOT(updateEditActions()));
    connect(m_projectTree, SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)), this, SLOT(projectTabMoved()));
    connect(m_filterEdit, SIGNAL(textChanged(QString)), this, SLOT(projectFilterChanged()));
    connect(m_tabs, SIGNAL(currentChanged(int)), this, SLOT(projectTabMoved()));
    connect(m_scriptEdit, SIGNAL(updateUI()), this, SLOT(updateEditActions()));
    if (m_scriptEdit->textEdit()) {
        m_scriptEdit->textEdit()->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(m_scriptEdit->textEdit(), SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(scriptContextMenu(QPoint)));
        connect(m_scriptEdit->textEdit(), SIGNAL(textChanged()), this, SLOT(updateEditActions()));
    }
    m_projectTree->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_projectTree, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(projectContextMenu(QPoint)));
}
int MainWindow::loadedMessageCount() const
{
    return m_messageCount;
}
int MainWindow::imageResourceCount() const
{
    return m_imageCount;
}
void MainWindow::applyTheme(bool dark)
{
    const QString sheet = vmpThemeStyleSheet(dark);
    if (!sheet.isEmpty())
        setStyleSheet(sheet);
    vmpApplyTitleBarTheme(this, dark);
}
MainWindow::~MainWindow()
{
}
void MainWindow::logLine(const QString &line)
{
    if (m_log)
        m_log->appendPlainText(line);
    statusBar()->showMessage(line, 5000);
}
QStringList MainWindow::logLines() const
{
    return m_log ? m_log->toPlainText().split(QLatin1Char('\n')) : QStringList();
}
void MainWindow::notify(NotificationType type, BaseObject* sender, const QString & message)
{
    Q_UNUSED(sender);
    logLine(QStringLiteral("[notify %1] %2").arg(static_cast<int>(type)).arg(message));
}
void MainWindow::startProgress(const QString & caption, qulonglong max)
{
    QProgressBar *bar = statusBar()->findChild<QProgressBar *>(QStringLiteral("mainProgress"));
    if (!bar) {
        bar = new QProgressBar(statusBar());
        bar->setObjectName(QStringLiteral("mainProgress"));
        bar->setTextVisible(false);
        bar->setMaximumWidth(160);
        statusBar()->addPermanentWidget(bar);
    }
    bar->setVisible(true);
    bar->setRange(0, max > 0 ? static_cast<int>(max) : 0);
    bar->setValue(0);
    statusBar()->showMessage(caption);
}
void MainWindow::stepProgress(qulonglong value)
{
    QProgressBar *bar = statusBar()->findChild<QProgressBar *>(QStringLiteral("mainProgress"));
    if (bar) {
        if (bar->maximum() > 0)
            bar->setValue(qMin(bar->maximum(), bar->value() + static_cast<int>(value)));
        else
            bar->setValue(static_cast<int>(value));
    }
    statusBar()->showMessage(QStringLiteral("Step %1").arg(value));
}
void MainWindow::endStage()
{
    QProgressBar *bar = statusBar()->findChild<QProgressBar *>(QStringLiteral("mainProgress"));
    if (bar)
        bar->setVisible(false);
    statusBar()->clearMessage();
}
void MainWindow::projectFilterChanged()
{
    if (m_filterEdit)
        setProjectFilterText(m_filterEdit->text());
}
void MainWindow::setProjectFilterText(const QString &text)
{
    m_filterText = text.trimmed();
    for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *top = m_projectTree->topLevelItem(i);
        bool topVisible = false;
        for (int j = 0; j < top->childCount(); ++j) {
            QTreeWidgetItem *child = top->child(j);
            const bool match = m_filterText.isEmpty()
                || child->text(0).contains(m_filterText, Qt::CaseInsensitive)
                || child->text(1).contains(m_filterText, Qt::CaseInsensitive);
            child->setHidden(!match);
            if (match)
                topVisible = true;
        }
        const bool topMatch = m_filterText.isEmpty()
            || top->text(0).contains(m_filterText, Qt::CaseInsensitive);
        top->setHidden(!topMatch && !topVisible);
        if (!m_filterText.isEmpty() && topVisible)
            top->setExpanded(true);
    }
}
MainWindow::NodeKind MainWindow::currentNodeKind() const
{
    QTreeWidgetItem *item = m_projectTree ? m_projectTree->currentItem() : Q_NULLPTR;
    if (!item)
        return NodeNone;
    return static_cast<NodeKind>(item->data(0, kKindRole).toInt());
}
int MainWindow::currentNodeIndex() const
{
    QTreeWidgetItem *item = m_projectTree ? m_projectTree->currentItem() : Q_NULLPTR;
    if (!item)
        return -1;
    return item->data(1, kIndexRole).toInt();
}
int MainWindow::functionCount() const
{
    return static_cast<int>(m_project.protection.procedures.size());
}
int MainWindow::treeTopLevelCount() const
{
    return m_projectTree ? m_projectTree->topLevelItemCount() : 0;
}
QString MainWindow::projectDir() const
{
    if (m_filePath.isEmpty())
        return QDir::currentPath();
    return QFileInfo(m_filePath).absolutePath();
}
QString MainWindow::compilationName(int type)
{
    switch (type) {
    case 0: return QStringLiteral("Virtualization");
    case 1: return QStringLiteral("Mutation");
    case 2: return QStringLiteral("Ultra");
    case 3: return QStringLiteral("VirtualizationLockByKey");
    case 4: return QStringLiteral("UltraLockByKey");
    case 0xff: return QStringLiteral("None");
    default: return QStringLiteral("Unknown");
    }
}
QString MainWindow::decodeOptionsSummary(quint32 raw, const vmpcfg::Project &project)
{
    const vmpcfg::DecodedOptions d = vmpcfg::decode_options(raw, project);
    QStringList on;
    if (d.debugMode) on << QStringLiteral("DebugMode");
    if (d.cryptValues) on << QStringLiteral("CryptValues");
    if (d.includeWatermark) on << QStringLiteral("IncludeWatermark");
    if (d.runnerCrc) on << QStringLiteral("RunnerCRC");
    if (d.encryptRegs) on << QStringLiteral("EncryptRegs");
    if (d.stripFixups) on << QStringLiteral("StripFixups");
    if (d.pack) on << QStringLiteral("Pack");
    if (d.importProtection) on << QStringLiteral("ImportProtection");
    if (d.checkDebugger) on << QStringLiteral("CheckDebugger");
    if (d.checkVirtualMachine) on << QStringLiteral("CheckVirtualMachine");
    if (d.memoryProtection) on << QStringLiteral("MemoryProtection");
    if (d.resourceProtection) on << QStringLiteral("ResourceProtection");
    if (d.checkKernelDebugger) on << QStringLiteral("CheckKernelDebugger");
    if (d.stripDebugInfo) on << QStringLiteral("StripDebugInfo");
    if (d.loader) on << QStringLiteral("Loader");
    if (d.internalMemoryProtection) on << QStringLiteral("InternalMemoryProtection");
    if (d.virtualFiles) on << QStringLiteral("VirtualFiles");
    if (d.loaderCrc) on << QStringLiteral("LoaderCRC");
    if (d.unregisteredVersion) on << QStringLiteral("UnregisteredVersion");
    if (d.encryptBytecode) on << QStringLiteral("EncryptBytecode");
    if (on.isEmpty())
        return QStringLiteral("0x%1 (none)").arg(raw, 8, 16, QLatin1Char('0'));
    return QStringLiteral("0x%1 (%2)").arg(raw, 8, 16, QLatin1Char('0')).arg(on.join(QStringLiteral(", ")));
}
void MainWindow::populateTree()
{
    if (!m_projectTree)
        return;
    const bool block = m_projectTree->blockSignals(true);
    m_projectTree->clear();
    const vmpcfg::ProtectionSettings &ps = m_project.protection;
    QTreeWidgetItem *prot = new QTreeWidgetItem(m_projectTree);
    prot->setText(0, QStringLiteral("Protection"));
    prot->setText(1, ps.inputFileName.empty() ? QStringLiteral("(no input)") : QString::fromUtf8(ps.inputFileName.c_str()));
    setupItem(prot, NodeRoot, 0);
    const vmpcfg::DecodedOptions d = vmpcfg::decode_options(ps.options, m_project);
    struct Row { const char *name; QString value; };
    QList<QPair<QString, QString> > rows;
    rows << qMakePair(QStringLiteral("Input file"), ps.inputFileName.empty() ? QString() : QString::fromUtf8(ps.inputFileName.c_str()));
    rows << qMakePair(QStringLiteral("Output file"), ps.outputFileName.empty() ? QString() : QString::fromUtf8(ps.outputFileName.c_str()));
    rows << qMakePair(QStringLiteral("Options"), decodeOptionsSummary(ps.options, m_project));
    rows << qMakePair(QStringLiteral("VM section"), QString::fromUtf8(d.vmSectionName.c_str()));
    rows << qMakePair(QStringLiteral("VM complexity"), QString::number(d.vmComplexity));
    rows << qMakePair(QStringLiteral("VM instances"), QString::number(d.vmInstances));
    rows << qMakePair(QStringLiteral("Compression mode"), QString::number(ps.compressionMode));
    rows << qMakePair(QStringLiteral("Watermark"), ps.waterMarkName.empty() ? QString() : QString::fromUtf8(ps.waterMarkName.c_str()));
    rows << qMakePair(QStringLiteral("HWID"), ps.hwid.has_value() ? QString::fromUtf8(ps.hwid->c_str()) : QString());
    rows << qMakePair(QStringLiteral("Activation server"), ps.activationServer.has_value() ? QString::fromUtf8(ps.activationServer->c_str()) : QString());
    rows << qMakePair(QStringLiteral("License data file"), ps.licenseDataFileName.empty() ? QString() : QString::fromUtf8(ps.licenseDataFileName.c_str()));
    rows << qMakePair(QStringLiteral("Run parameters"), ps.runParameters.empty() ? QString() : QString::fromUtf8(ps.runParameters.c_str()));
    for (int i = 0; i < rows.size(); ++i) {
        QTreeWidgetItem *row = new QTreeWidgetItem(prot);
        row->setText(0, rows.at(i).first);
        row->setText(1, rows.at(i).second);
        setupItem(row, NodeSetting, i);
    }
    prot->setExpanded(true);
    QTreeWidgetItem *funcs = new QTreeWidgetItem(m_projectTree);
    funcs->setText(0, QStringLiteral("Functions (%1)").arg(static_cast<int>(ps.procedures.size())));
    funcs->setText(1, QStringLiteral("%1 folders").arg(static_cast<int>(ps.folders.size())));
    setupItem(funcs, NodeRoot, 1);
    for (std::size_t i = 0; i < ps.procedures.size(); ++i) {
        const vmpcfg::Procedure &pr = ps.procedures[i];
        QTreeWidgetItem *item = new QTreeWidgetItem(funcs);
        const QString name = !pr.mapAddress.empty() ? QString::fromUtf8(pr.mapAddress.c_str())
                                                    : QString::fromUtf8(pr.address.c_str());
        item->setText(0, name.isEmpty() ? QStringLiteral("<function %1>").arg(i) : name);
        item->setText(1, compilationName(pr.compilationType) + QStringLiteral(" | ")
                  + (pr.includedInCompilation ? QStringLiteral("included") : QStringLiteral("excluded")));
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        setupItem(item, NodeFunction, static_cast<int>(i));
    }
    funcs->setExpanded(true);
    QTreeWidgetItem *folders = new QTreeWidgetItem(m_projectTree);
    folders->setText(0, QStringLiteral("Folders (%1)").arg(static_cast<int>(ps.folders.size())));
    setupItem(folders, NodeRoot, 2);
    for (std::size_t i = 0; i < ps.folders.size(); ++i) {
        QTreeWidgetItem *item = new QTreeWidgetItem(folders);
        item->setText(0, QString::fromUtf8(ps.folders[i].name.c_str()));
        item->setText(1, ps.folders[i].parent.has_value() ? QStringLiteral("parent %1").arg(*ps.folders[i].parent) : QStringLiteral("root"));
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        setupItem(item, NodeFunctionFolder, static_cast<int>(i));
    }
    QTreeWidgetItem *licenses = new QTreeWidgetItem(m_projectTree);
    licenses->setText(0, QStringLiteral("Licenses (%1)").arg(static_cast<int>(m_project.licenseManager.licenses.size())));
    licenses->setText(1, m_project.licenseManager.populated
                      ? QString::fromUtf8(m_project.licenseManager.productCode.c_str()) : QString());
    setupItem(licenses, NodeRoot, 3);
    for (std::size_t i = 0; i < m_project.licenseManager.licenses.size(); ++i) {
        const vmpcfg::LicenseEntry &le = m_project.licenseManager.licenses[i];
        QTreeWidgetItem *item = new QTreeWidgetItem(licenses);
        const QString name = QString::fromUtf8(le.customerName.c_str());
        item->setText(0, name.isEmpty() ? QStringLiteral("<license %1>").arg(i) : name);
        item->setText(1, QString::fromUtf8(le.customerEmail.c_str()) + (le.blocked ? QStringLiteral(" | blocked") : QString()));
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        setupItem(item, NodeLicense, static_cast<int>(i));
    }
    QTreeWidgetItem *watermarks = new QTreeWidgetItem(m_projectTree);
    watermarks->setText(0, QStringLiteral("Watermarks (%1)").arg(static_cast<int>(m_project.watermarks.size())));
    setupItem(watermarks, NodeRoot, 4);
    for (std::size_t i = 0; i < m_project.watermarks.size(); ++i) {
        const vmpcfg::Watermark &wm = m_project.watermarks[i];
        QTreeWidgetItem *item = new QTreeWidgetItem(watermarks);
        item->setText(0, QString::fromUtf8(wm.name.c_str()));
        item->setText(1, wm.enabled ? QString::fromUtf8(wm.value.c_str()) : QStringLiteral("disabled"));
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        setupItem(item, NodeWatermark, static_cast<int>(i));
    }
    QTreeWidgetItem *dlls = new QTreeWidgetItem(m_projectTree);
    dlls->setText(0, QStringLiteral("DLLs (%1)").arg(static_cast<int>(m_project.dllBox.dlls.size())));
    dlls->setText(1, m_project.dllBox.includedInCompilation ? QStringLiteral("included") : QStringLiteral("excluded"));
    setupItem(dlls, NodeRoot, 5);
    for (std::size_t i = 0; i < m_project.dllBox.dlls.size(); ++i) {
        const vmpcfg::DllEntry &dl = m_project.dllBox.dlls[i];
        QTreeWidgetItem *item = new QTreeWidgetItem(dlls);
        item->setText(0, QString::fromUtf8(dl.name.c_str()));
        item->setText(1, QString::fromUtf8(dl.fileName.c_str()));
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        setupItem(item, NodeDll, static_cast<int>(i));
    }
    QTreeWidgetItem *messages = new QTreeWidgetItem(m_projectTree);
    messages->setText(0, QStringLiteral("Messages (%1)").arg(static_cast<int>(ps.messages.size())));
    setupItem(messages, NodeRoot, 6);
    for (std::size_t i = 0; i < ps.messages.size(); ++i) {
        QTreeWidgetItem *item = new QTreeWidgetItem(messages);
        item->setText(0, QStringLiteral("%1").arg(ps.messages[i].id));
        item->setText(1, QString::fromUtf8(ps.messages[i].text.c_str()));
        setupItem(item, NodeMessage, static_cast<int>(i));
    }
    QTreeWidgetItem *script = new QTreeWidgetItem(m_projectTree);
    const int scriptBytes = m_scriptEdit ? m_scriptEdit->text().toUtf8().size()
                                         : static_cast<int>(m_project.script.text.size());
    script->setText(0, QStringLiteral("Script"));
    script->setText(1, QStringLiteral("%1 | %2 bytes | %3")
                     .arg(m_project.script.includedInCompilation ? QStringLiteral("included") : QStringLiteral("excluded"))
                     .arg(scriptBytes)
                     .arg(m_project.script.present ? QStringLiteral("present") : QStringLiteral("not present")));
    setupItem(script, NodeScript, 0);
    m_projectTree->resizeColumnToContents(0);
    m_projectTree->blockSignals(block);
    if (!m_filterText.isEmpty())
        setProjectFilterText(m_filterText);
}
bool MainWindow::loadProjectFile(const QString &filename)
{
    const QByteArray native = filename.toLocal8Bit();
    const vmpcfg::ParseResult result = vmpcfg::parse_file(native.constData());
    if (!result.ok) {
        logLine(QStringLiteral("Load failed: %1: %2 (line %3)")
                .arg(QString::fromUtf8(result.errorCode.c_str()))
                .arg(QString::fromUtf8(result.errorDetail.c_str()))
                .arg(result.errorLine));
        return false;
    }
    m_project = result.project;
    m_filePath = QFileInfo(filename).absoluteFilePath();
    m_projectLoaded = true;
    m_fileChanged = false;
    m_lastCompileOk = 0;
    m_lastOutputPath.clear();
    m_lastCompileReport.clear();
    if (m_scriptEdit) {
        m_scriptEdit->setText(QString::fromUtf8(m_project.script.text.c_str()));
        m_scriptEdit->setSavePoint();
    }
    populateTree();
    logLine(QStringLiteral("Loaded project: %1 | functions=%2 licenses=%3 watermarks=%4 dlls=%5 script=%6 bytes")
            .arg(m_filePath)
            .arg(static_cast<int>(m_project.protection.procedures.size()))
            .arg(static_cast<int>(m_project.licenseManager.licenses.size()))
            .arg(static_cast<int>(m_project.watermarks.size()))
            .arg(static_cast<int>(m_project.dllBox.dlls.size()))
            .arg(static_cast<int>(m_project.script.text.size())));
    addRecentFile(m_filePath);
    refreshEditActions();
    return true;
}
void MainWindow::addRecentFile(const QString &path)
{
    if (path.isEmpty())
        return;
    m_recentFiles.removeAll(path);
    m_recentFiles.prepend(path);
    while (m_recentFiles.size() > 10)
        m_recentFiles.removeLast();
    saveRecentFiles();
}
void MainWindow::saveRecentFiles()
{
    QSettings().setValue(QStringLiteral("recentFiles"), m_recentFiles.join(QLatin1Char('\n')).toUtf8());
}
bool MainWindow::saveProjectTo(const QString &filename)
{
    if (!m_projectLoaded) {
        logLine(QStringLiteral("Save failed: no project loaded"));
        return false;
    }
    if (m_scriptEdit) {
        const std::string text = m_scriptEdit->text().toUtf8().constData();
        if (m_project.script.present || !text.empty() || !m_project.script.includedInCompilation) {
            m_project.script.present = true;
            m_project.script.hasCdata = true;
            m_project.script.text = text;
        }
    }
    std::string error;
    const QByteArray native = filename.toLocal8Bit();
    if (!vmpcfg::serialize_file(native.constData(), m_project, error)) {
        logLine(QStringLiteral("Save failed: %1: %2").arg(filename).arg(QString::fromUtf8(error.c_str())));
        return false;
    }
    m_filePath = QFileInfo(filename).absoluteFilePath();
    m_fileChanged = false;
    if (m_scriptEdit)
        m_scriptEdit->setSavePoint();
    const qint64 bytes = QFileInfo(m_filePath).size();
    logLine(QStringLiteral("Saved project: %1 (%2 bytes)").arg(m_filePath).arg(bytes));
    addRecentFile(m_filePath);
    populateTree();
    return true;
}
void MainWindow::open()
{
    const QString file = QFileDialog::getOpenFileName(this, QStringLiteral("Open"), QString(),
        QStringLiteral("VMProtect projects (*.vmp);;All files (*)"));
    if (!file.isEmpty()) {
        loadFile(file);
    }
}
void MainWindow::loadFile(const QString & filenameOrBundle)
{
    loadProjectFile(filenameOrBundle);
}
bool MainWindow::save()
{
    if (!m_projectLoaded) {
        logLine(QStringLiteral("Save skipped: no project loaded"));
        return false;
    }
    if (m_filePath.isEmpty()) {
        const QString file = QFileDialog::getSaveFileName(this, QStringLiteral("Save As"), QString(),
            QStringLiteral("VMProtect projects (*.vmp);;All files (*)"));
        if (file.isEmpty())
            return false;
        return saveProjectTo(file);
    }
    return saveProjectTo(m_filePath);
}
void MainWindow::saveAs()
{
    if (!m_projectLoaded) {
        logLine(QStringLiteral("Save As skipped: no project loaded"));
        return;
    }
    const QString file = QFileDialog::getSaveFileName(this, QStringLiteral("Save As"),
        m_filePath.isEmpty() ? QStringLiteral("project.vmp") : m_filePath,
        QStringLiteral("VMProtect projects (*.vmp);;All files (*)"));
    if (!file.isEmpty())
        saveProjectTo(file);
}
void MainWindow::saveLicenses()
{
    if (!m_projectLoaded) {
        logLine(QStringLiteral("Save licenses skipped: no project loaded"));
        return;
    }
    QString target = m_project.protection.licenseDataFileName.empty()
        ? QString() : QString::fromUtf8(m_project.protection.licenseDataFileName.c_str());
    if (target.isEmpty()) {
        if (m_filePath.isEmpty()) {
            logLine(QStringLiteral("Save licenses failed: no license data file configured and no project path"));
            return;
        }
        target = m_filePath + QStringLiteral(".lic");
    }
    const QByteArray xml = QByteArray::fromStdString(vmpcfg::serialize_xml(m_project));
    QFile out(target);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        logLine(QStringLiteral("Save licenses failed: cannot write %1: %2").arg(target).arg(out.errorString()));
        return;
    }
    out.write(xml);
    out.close();
    logLine(QStringLiteral("Saved license data: %1 (%2 bytes, %3 licenses)")
            .arg(target).arg(xml.size()).arg(static_cast<int>(m_project.licenseManager.licenses.size())));
}
bool MainWindow::closeFile()
{
    m_project = vmpcfg::Project();
    m_filePath.clear();
    m_projectLoaded = false;
    m_fileChanged = false;
    m_lastCompileOk = 0;
    m_lastOutputPath.clear();
    m_lastCompileReport.clear();
    if (m_scriptEdit) {
        m_scriptEdit->setText(QString());
        m_scriptEdit->setSavePoint();
    }
    if (m_projectTree)
        m_projectTree->clear();
    logLine(QStringLiteral("Closed project"));
    refreshEditActions();
    return true;
}
void MainWindow::projectTabMoved()
{
    if (m_tabs)
        logLine(QStringLiteral("Tab selected: %1").arg(m_tabs->tabText(m_tabs->currentIndex())));
}
void MainWindow::scriptNotify(SCNotification* scn)
{
    if (scn)
        logLine(QStringLiteral("Script notification code=%1").arg(scn->nmhdr.code));
    else
        logLine(QStringLiteral("Script notification (null)"));
    refreshEditActions();
}
void MainWindow::undo()
{
    if (m_scriptEdit)
        m_scriptEdit->undo();
    refreshEditActions();
}
void MainWindow::redo()
{
    if (m_scriptEdit)
        m_scriptEdit->redo();
    refreshEditActions();
}
void MainWindow::copy()
{
    if (m_scriptEdit)
        m_scriptEdit->copy();
    refreshEditActions();
}
void MainWindow::cut()
{
    if (m_scriptEdit)
        m_scriptEdit->cut();
    refreshEditActions();
}
void MainWindow::paste()
{
    if (m_scriptEdit)
        m_scriptEdit->paste();
    refreshEditActions();
}
void MainWindow::refreshEditActions()
{
    if (!m_scriptEdit || !m_scriptEdit->textEdit())
        return;
    QPlainTextEdit *edit = m_scriptEdit->textEdit();
    QTextDocument *doc = edit->document();
    if (m_undoAct)
        m_undoAct->setEnabled(doc->isUndoAvailable());
    if (m_redoAct)
        m_redoAct->setEnabled(doc->isRedoAvailable());
    const bool hasSelection = edit->textCursor().hasSelection();
    if (m_cutAct)
        m_cutAct->setEnabled(hasSelection);
    if (m_copyAct)
        m_copyAct->setEnabled(hasSelection);
    QClipboard *clipboard = QApplication::clipboard();
    if (m_pasteAct)
        m_pasteAct->setEnabled(clipboard && !clipboard->text().isEmpty());
    if (m_executeOriginalAct)
        m_executeOriginalAct->setEnabled(m_projectLoaded && !resolveInputPath().isEmpty());
    if (m_executeProtectedAct)
        m_executeProtectedAct->setEnabled(m_projectLoaded && !m_lastOutputPath.isEmpty());
}
void MainWindow::updateEditActions()
{
    refreshEditActions();
}
void MainWindow::markModified()
{
    m_fileChanged = true;
    if (isProjectLoaded())
        setWindowTitle(QStringLiteral("VMProtect Ultimate - %1 *").arg(QFileInfo(m_filePath).fileName()));
}
bool MainWindow::addFunctionNamed(const QString &address, int compilationType)
{
    if (address.trimmed().isEmpty())
        return false;
    vmpcfg::Procedure p;
    p.mapAddress = address.trimmed().toUtf8().constData();
    p.includedInCompilation = true;
    p.hasIncludedInCompilation = true;
    p.compilationType = compilationType;
    p.hasCompilationType = true;
    p.index = static_cast<std::uint32_t>(m_project.protection.procedures.size());
    m_project.protection.procedures.push_back(p);
    m_project.protection.hasProcedures = true;
    m_projectLoaded = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Added function: %1 (%2)").arg(address).arg(compilationName(compilationType)));
    return true;
}
bool MainWindow::addFolderNamed(const QString &name)
{
    if (name.trimmed().isEmpty())
        return false;
    vmpcfg::Folder f;
    f.name = name.trimmed().toUtf8().constData();
    f.position = static_cast<int>(m_project.protection.folders.size());
    m_project.protection.folders.push_back(f);
    m_project.protection.hasFolders = true;
    m_projectLoaded = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Added folder: %1").arg(name));
    return true;
}
bool MainWindow::addLicenseNamed(const QString &name, const QString &email)
{
    if (name.trimmed().isEmpty())
        return false;
    vmpcfg::LicenseEntry le;
    le.customerName = name.trimmed().toUtf8().constData();
    le.customerEmail = email.trimmed().toUtf8().constData();
    le.date = QDate::currentDate().toString(Qt::ISODate).toUtf8().constData();
    m_project.licenseManager.licenses.push_back(le);
    m_project.licenseManager.populated = true;
    m_project.licenseManager.hasElement = true;
    m_projectLoaded = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Added license: %1 <%2>").arg(name).arg(email));
    return true;
}
bool MainWindow::addWatermarkNamed(const QString &name)
{
    if (name.trimmed().isEmpty())
        return false;
    vmpcfg::Watermark wm;
    wm.id = m_project.watermarks.size() + 1;
    wm.name = name.trimmed().toUtf8().constData();
    wm.value = "1";
    wm.useCount = 0;
    wm.enabled = true;
    m_project.watermarks.push_back(wm);
    m_projectLoaded = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Added watermark: %1").arg(name));
    return true;
}
bool MainWindow::addDllNamed(const QString &name, const QString &fileName)
{
    if (name.trimmed().isEmpty())
        return false;
    m_project.dllBox.present = true;
    vmpcfg::DllEntry dl;
    dl.name = name.trimmed().toUtf8().constData();
    dl.fileName = fileName.toUtf8().constData();
    dl.action = vmpcfg::faLoad;
    m_project.dllBox.dlls.push_back(dl);
    m_projectLoaded = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Added DLL: %1 -> %2").arg(name).arg(fileName));
    return true;
}
bool MainWindow::renameNode(NodeKind kind, int index, const QString &newName)
{
    if (newName.trimmed().isEmpty() || index < 0)
        return false;
    const std::string name = newName.trimmed().toUtf8().constData();
    bool ok = false;
    switch (kind) {
    case NodeFunction:
        if (index < static_cast<int>(m_project.protection.procedures.size())) {
            m_project.protection.procedures[index].mapAddress = name;
            ok = true;
        }
        break;
    case NodeFunctionFolder:
        if (index < static_cast<int>(m_project.protection.folders.size())) {
            m_project.protection.folders[index].name = name;
            ok = true;
        }
        break;
    case NodeLicense:
        if (index < static_cast<int>(m_project.licenseManager.licenses.size())) {
            m_project.licenseManager.licenses[index].customerName = name;
            ok = true;
        }
        break;
    case NodeWatermark:
        if (index < static_cast<int>(m_project.watermarks.size())) {
            m_project.watermarks[index].name = name;
            ok = true;
        }
        break;
    case NodeDll:
        if (index < static_cast<int>(m_project.dllBox.dlls.size())) {
            m_project.dllBox.dlls[index].name = name;
            ok = true;
        }
        break;
    default:
        break;
    }
    if (ok) {
        populateTree();
        markModified();
        logLine(QStringLiteral("Renamed node %1[%2] to %3").arg(static_cast<int>(kind)).arg(index).arg(newName));
    }
    return ok;
}
bool MainWindow::deleteNode(NodeKind kind, int index)
{
    if (index < 0)
        return false;
    bool ok = false;
    switch (kind) {
    case NodeFunction:
        if (index < static_cast<int>(m_project.protection.procedures.size())) {
            m_project.protection.procedures.erase(m_project.protection.procedures.begin() + index);
            ok = true;
        }
        break;
    case NodeFunctionFolder:
        if (index < static_cast<int>(m_project.protection.folders.size())) {
            m_project.protection.folders.erase(m_project.protection.folders.begin() + index);
            for (std::size_t i = 0; i < m_project.protection.procedures.size(); ++i) {
                std::optional<int> &f = m_project.protection.procedures[i].folder;
                if (f.has_value()) {
                    if (*f == index) f.reset();
                    else if (*f > index) *f = *f - 1;
                }
            }
            ok = true;
        }
        break;
    case NodeLicense:
        if (index < static_cast<int>(m_project.licenseManager.licenses.size())) {
            m_project.licenseManager.licenses.erase(m_project.licenseManager.licenses.begin() + index);
            ok = true;
        }
        break;
    case NodeWatermark:
        if (index < static_cast<int>(m_project.watermarks.size())) {
            m_project.watermarks.erase(m_project.watermarks.begin() + index);
            ok = true;
        }
        break;
    case NodeDll:
        if (index < static_cast<int>(m_project.dllBox.dlls.size())) {
            m_project.dllBox.dlls.erase(m_project.dllBox.dlls.begin() + index);
            ok = true;
        }
        break;
    default:
        break;
    }
    if (ok) {
        populateTree();
        markModified();
        logLine(QStringLiteral("Deleted node %1[%2]").arg(static_cast<int>(kind)).arg(index));
    }
    return ok;
}
bool MainWindow::setFunctionCompilation(int index, int compilationType)
{
    if (index < 0 || index >= static_cast<int>(m_project.protection.procedures.size()))
        return false;
    vmpcfg::Procedure &p = m_project.protection.procedures[index];
    p.compilationType = compilationType;
    p.hasCompilationType = true;
    p.includedInCompilation = (compilationType != 0xff);
    p.hasIncludedInCompilation = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Function %1 compilation=%2").arg(index).arg(compilationName(compilationType)));
    return true;
}
bool MainWindow::setFunctionIncluded(int index, bool included)
{
    if (index < 0 || index >= static_cast<int>(m_project.protection.procedures.size()))
        return false;
    vmpcfg::Procedure &p = m_project.protection.procedures[index];
    p.includedInCompilation = included;
    p.hasIncludedInCompilation = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Function %1 included=%2").arg(index).arg(included ? 1 : 0));
    return true;
}
bool MainWindow::selectFirstFunction()
{
    if (!m_projectTree)
        return false;
    QTreeWidgetItemIterator it(m_projectTree);
    while (*it) {
        if ((*it)->data(0, kKindRole).toInt() == NodeFunction) {
            m_projectTree->setCurrentItem(*it);
            return true;
        }
        ++it;
    }
    return false;
}
void MainWindow::projectItemChanged()
{
    if (!m_projectLoaded || !m_projectTree)
        return;
    QTreeWidgetItem *item = m_projectTree->currentItem();
    if (!item)
        return;
    const NodeKind kind = static_cast<NodeKind>(item->data(0, kKindRole).toInt());
    const int index = item->data(1, kIndexRole).toInt();
    QString current;
    switch (kind) {
    case NodeFunction:
        if (index >= 0 && index < static_cast<int>(m_project.protection.procedures.size()))
            current = QString::fromUtf8(m_project.protection.procedures[index].mapAddress.c_str());
        break;
    case NodeFunctionFolder:
        if (index >= 0 && index < static_cast<int>(m_project.protection.folders.size()))
            current = QString::fromUtf8(m_project.protection.folders[index].name.c_str());
        break;
    case NodeLicense:
        if (index >= 0 && index < static_cast<int>(m_project.licenseManager.licenses.size()))
            current = QString::fromUtf8(m_project.licenseManager.licenses[index].customerName.c_str());
        break;
    case NodeWatermark:
        if (index >= 0 && index < static_cast<int>(m_project.watermarks.size()))
            current = QString::fromUtf8(m_project.watermarks[index].name.c_str());
        break;
    case NodeDll:
        if (index >= 0 && index < static_cast<int>(m_project.dllBox.dlls.size()))
            current = QString::fromUtf8(m_project.dllBox.dlls[index].name.c_str());
        break;
    default:
        break;
    }
    if (!current.isNull() && item->text(0) != current)
        renameNode(kind, index, item->text(0));
}
void MainWindow::treeItemDoubleClicked(const QModelIndex & index)
{
    if (!m_projectTree || !index.isValid())
        return;
    QTreeWidgetItem *item = m_projectTree->currentItem();
    if (!item)
        return;
    m_projectTree->setCurrentItem(item);
    logLine(QStringLiteral("Selected: %1 = %2").arg(item->text(0)).arg(item->text(1)));
}
void MainWindow::scriptModeClicked()
{
    m_project.script.includedInCompilation = !m_project.script.includedInCompilation;
    m_project.script.hasIncludedInCompilation = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Script included in compilation: %1").arg(m_project.script.includedInCompilation ? 1 : 0));
}
void MainWindow::addFunction()
{
    bool ok = false;
    const QString address = QInputDialog::getText(this, QStringLiteral("Add Function"),
        QStringLiteral("Mapped address (e.g. 0x401000 or 00401000):"), QLineEdit::Normal,
        QStringLiteral("0x401000"), &ok);
    if (ok && !address.trimmed().isEmpty())
        addFunctionNamed(address);
}
void MainWindow::addFolder()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("Add Folder"),
        QStringLiteral("Folder name:"), QLineEdit::Normal, QStringLiteral("Folder"), &ok);
    if (ok)
        addFolderNamed(name);
}
void MainWindow::addFunctionFolder()
{
    addFolder();
}
void MainWindow::rename()
{
    const NodeKind kind = currentNodeKind();
    const int index = currentNodeIndex();
    if (kind == NodeNone || kind == NodeRoot || kind == NodeScript) {
        logLine(QStringLiteral("Rename: select a function, folder, license, watermark or DLL first"));
        return;
    }
    QTreeWidgetItem *item = m_projectTree->currentItem();
    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("Rename"),
        QStringLiteral("New name:"), QLineEdit::Normal, item ? item->text(0) : QString(), &ok);
    if (ok)
        renameNode(kind, index, name);
}
void MainWindow::excludeFromCompilation()
{
    const NodeKind kind = currentNodeKind();
    if (kind != NodeFunction) {
        logLine(QStringLiteral("Exclude: select a function first"));
        return;
    }
    const int index = currentNodeIndex();
    if (index >= 0 && index < static_cast<int>(m_project.protection.procedures.size()))
        setFunctionIncluded(index, !m_project.protection.procedures[index].includedInCompilation);
}
void MainWindow::mutationChecked()
{
    if (currentNodeKind() == NodeFunction)
        setFunctionCompilation(currentNodeIndex(), 1);
    else
        logLine(QStringLiteral("Mutation: select a function first"));
}
void MainWindow::virtualizationChecked()
{
    if (currentNodeKind() == NodeFunction)
        setFunctionCompilation(currentNodeIndex(), 0);
    else
        logLine(QStringLiteral("Virtualization: select a function first"));
}
void MainWindow::ultraChecked()
{
    if (currentNodeKind() == NodeFunction)
        setFunctionCompilation(currentNodeIndex(), 2);
    else
        logLine(QStringLiteral("Ultra: select a function first"));
}
void MainWindow::block()
{
    const NodeKind kind = currentNodeKind();
    const int index = currentNodeIndex();
    if (kind == NodeLicense && index >= 0
        && index < static_cast<int>(m_project.licenseManager.licenses.size())) {
        vmpcfg::LicenseEntry &le = m_project.licenseManager.licenses[index];
        le.blocked = !le.blocked;
        le.hasBlocked = true;
        le.blockedRaw = le.blocked ? "true" : "false";
        populateTree();
        markModified();
        logLine(QStringLiteral("License %1 blocked=%2").arg(index).arg(le.blocked ? 1 : 0));
    } else if (kind == NodeWatermark && index >= 0
               && index < static_cast<int>(m_project.watermarks.size())) {
        vmpcfg::Watermark &wm = m_project.watermarks[index];
        wm.enabled = !wm.enabled;
        populateTree();
        markModified();
        logLine(QStringLiteral("Watermark %1 enabled=%2").arg(index).arg(wm.enabled ? 1 : 0));
    } else {
        logLine(QStringLiteral("Block: select a license or watermark first"));
    }
}
void MainWindow::del()
{
    const NodeKind kind = currentNodeKind();
    const int index = currentNodeIndex();
    if (kind == NodeFunction || kind == NodeFunctionFolder || kind == NodeLicense
        || kind == NodeWatermark || kind == NodeDll)
        deleteNode(kind, index);
    else
        logLine(QStringLiteral("Delete: select a function, folder, license, watermark or DLL first"));
}
void MainWindow::functionDel()
{
    if (currentNodeKind() == NodeFunction)
        deleteNode(NodeFunction, currentNodeIndex());
    else
        logLine(QStringLiteral("Delete function: select a function first"));
}
void MainWindow::homePage()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com")));
}
void MainWindow::help()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
void MainWindow::about()
{
    AboutDialog dialog(this);
    dialog.exec();
}
void MainWindow::projectModified()
{
    markModified();
    logLine(QStringLiteral("Project modified"));
}
void MainWindow::projectNodeRemoved(ProjectNode* node)
{
    Q_UNUSED(node);
    populateTree();
    logLine(QStringLiteral("Project node removed"));
}
void MainWindow::projectNodeUpdated(ProjectNode* node)
{
    Q_UNUSED(node);
    populateTree();
}
void MainWindow::projectObjectRemoved(void* object)
{
    Q_UNUSED(object);
    populateTree();
    logLine(QStringLiteral("Project object removed"));
}
QString MainWindow::resolveInputPath() const
{
    if (m_project.protection.inputFileName.empty())
        return QString();
    const QString input = QString::fromUtf8(m_project.protection.inputFileName.c_str());
    QFileInfo fi(input);
    if (fi.isAbsolute())
        return fi.absoluteFilePath();
    return QFileInfo(projectDir() + QLatin1Char('/') + input).absoluteFilePath();
}
QString MainWindow::resolveOutputPath() const
{
    if (!m_project.protection.outputFileName.empty()) {
        const QString out = QString::fromUtf8(m_project.protection.outputFileName.c_str());
        QFileInfo fi(out);
        if (fi.isAbsolute())
            return fi.absoluteFilePath();
        return QFileInfo(projectDir() + QLatin1Char('/') + out).absoluteFilePath();
    }
    const QString in = resolveInputPath();
    if (in.isEmpty())
        return QString();
    QFileInfo fi(in);
    return fi.absolutePath() + QLatin1Char('/') + fi.completeBaseName() + QStringLiteral(".vmp.exe");
}
bool MainWindow::compileProject()
{
    m_lastCompileReport.clear();
    m_lastCompileOk = 0;
    if (!m_projectLoaded) {
        m_lastCompileReport = QStringLiteral("compile failed: no project loaded");
        logLine(m_lastCompileReport);
        return false;
    }
    if (m_scriptEdit) {
        const std::string text = m_scriptEdit->text().toUtf8().constData();
        if (m_project.script.present || !text.empty()) {
            m_project.script.present = true;
            m_project.script.hasCdata = true;
            m_project.script.text = text;
        }
    }
    const std::vector<vmpcfg::ValidationIssue> issues = vmpcfg::validate(m_project);
    if (!issues.empty()) {
        QStringList lines;
        for (std::size_t i = 0; i < issues.size(); ++i) {
            const QString line = QStringLiteral("Validation: %1: %2")
                .arg(QString::fromUtf8(issues[i].code.c_str()))
                .arg(QString::fromUtf8(issues[i].detail.c_str()));
            lines << line;
            logLine(line);
        }
        m_lastCompileReport = lines.join(QLatin1Char('\n'));
        logLine(QStringLiteral("Compile failed: %1 validation issue(s)").arg(static_cast<int>(issues.size())));
        return false;
    }
    const QString inputPath = resolveInputPath();
    QFile inFile(inputPath);
    if (!inFile.exists()) {
        m_lastCompileReport = QStringLiteral("compile failed: input file not found: %1").arg(inputPath);
        logLine(m_lastCompileReport);
        return false;
    }
    if (!inFile.open(QIODevice::ReadOnly)) {
        m_lastCompileReport = QStringLiteral("compile failed: cannot open input %1: %2").arg(inputPath).arg(inFile.errorString());
        logLine(m_lastCompileReport);
        return false;
    }
    const QByteArray rawBytes = inFile.readAll();
    inFile.close();
    if (rawBytes.isEmpty()) {
        m_lastCompileReport = QStringLiteral("compile failed: empty input file: %1").arg(inputPath);
        logLine(m_lastCompileReport);
        return false;
    }
    std::vector<std::uint8_t> image(rawBytes.constData(), rawBytes.constData() + rawBytes.size());
    const vmpcfg::DecodedOptions decoded = vmpcfg::decode_options(m_project.protection.options, m_project);
    vmp::peprotect::Options options;
    options.pack = decoded.pack;
    options.section_names = decoded.stripDebugInfo;
    options.seed = 0;
    for (std::size_t i = 0; i < m_project.protection.procedures.size(); ++i) {
        const vmpcfg::Procedure &p = m_project.protection.procedures[i];
        if (!p.includedInCompilation)
            continue;
        if (p.compilationType == 0 || p.compilationType == 3 || p.compilationType == 4)
            options.virtualize = true;
        if (p.compilationType == 1)
            options.mutation = true;
    }
    std::string error;
    std::vector<vmp::peprotect::StageReport> stages;
    const bool ok = vmp::peprotect::protect_pe(image, options, stages, &error);
    QStringList report;
    report << QStringLiteral("Input: %1 (%2 bytes)").arg(inputPath).arg(rawBytes.size());
    report << QStringLiteral("Options: mutation=%1 virtualize=%2 pack=%3 section_names=%4 seed=%5")
              .arg(options.mutation ? 1 : 0).arg(options.virtualize ? 1 : 0)
              .arg(options.pack ? 1 : 0).arg(options.section_names ? 1 : 0).arg(options.seed);
    for (std::size_t i = 0; i < stages.size(); ++i) {
        const vmp::peprotect::StageReport &st = stages[i];
        QString line = QStringLiteral("Stage %1 %2 [%3]: %4")
            .arg(i + 1)
            .arg(QString::fromUtf8(st.id))
            .arg(QString::fromUtf8(st.symbol))
            .arg(st.ran ? QStringLiteral("ran")
                        : (st.available ? QStringLiteral("skipped") : QStringLiteral("unavailable")));
        if (!st.reason.empty())
            line += QStringLiteral(" | %1").arg(QString::fromUtf8(st.reason.c_str()));
        report << line;
    }
    if (!ok) {
        report << QStringLiteral("Compile failed: %1").arg(QString::fromUtf8(error.c_str()));
        for (int i = 0; i < report.size(); ++i)
            logLine(report.at(i));
        m_lastCompileReport = report.join(QLatin1Char('\n'));
        return false;
    }
    const QString outputPath = resolveOutputPath();
    QFile outFile(outputPath);
    if (!outFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        report << QStringLiteral("Compile failed: cannot create output %1: %2").arg(outputPath).arg(outFile.errorString());
        for (int i = 0; i < report.size(); ++i)
            logLine(report.at(i));
        m_lastCompileReport = report.join(QLatin1Char('\n'));
        return false;
    }
    const qint64 written = outFile.write(reinterpret_cast<const char *>(image.data()), static_cast<qint64>(image.size()));
    outFile.close();
    if (written != static_cast<qint64>(image.size())) {
        report << QStringLiteral("Compile failed: short write %1 of %2 bytes").arg(written).arg(image.size());
        for (int i = 0; i < report.size(); ++i)
            logLine(report.at(i));
        m_lastCompileReport = report.join(QLatin1Char('\n'));
        return false;
    }
    const bool transformed = (rawBytes.size() != static_cast<int>(image.size()))
        || (std::memcmp(rawBytes.constData(), image.data(), static_cast<std::size_t>(rawBytes.size())) != 0);
    report << QStringLiteral("Output: %1 (%2 bytes) transformed=%3")
              .arg(outputPath).arg(image.size()).arg(transformed ? 1 : 0);
    report << QStringLiteral("Compile succeeded: %1 -> %2").arg(inputPath).arg(outputPath);
    for (int i = 0; i < report.size(); ++i)
        logLine(report.at(i));
    m_lastCompileReport = report.join(QLatin1Char('\n'));
    m_lastOutputPath = outputPath;
    m_lastCompileOk = 1;
    refreshEditActions();
    return true;
}
void MainWindow::compile()
{
    startProgress(QStringLiteral("Compiling..."), 1);
    const bool ok = compileProject();
    stepProgress(1);
    endStage();
    statusBar()->showMessage(ok ? QStringLiteral("Compile finished") : QStringLiteral("Compile failed"), 5000);
}
void MainWindow::executeOriginal()
{
    const QString path = resolveInputPath();
    if (path.isEmpty() || !QFileInfo(path).exists()) {
        logLine(QStringLiteral("Execute original failed: input not found: %1").arg(path));
        return;
    }
    const bool started = QProcess::startDetached(path, QStringList(), QFileInfo(path).absolutePath());
    logLine(QStringLiteral("Execute original: %1 (%2)").arg(path).arg(started ? QStringLiteral("started") : QStringLiteral("failed to start")));
}
void MainWindow::executeProtected()
{
    const QString path = m_lastOutputPath.isEmpty() ? resolveOutputPath() : m_lastOutputPath;
    if (path.isEmpty() || !QFileInfo(path).exists()) {
        logLine(QStringLiteral("Execute protected failed: output not found: %1").arg(path));
        return;
    }
    const bool started = QProcess::startDetached(path, QStringList(), QFileInfo(path).absolutePath());
    logLine(QStringLiteral("Execute protected: %1 (%2)").arg(path).arg(started ? QStringLiteral("started") : QStringLiteral("failed to start")));
}
void MainWindow::execute()
{
    if (!compileProject())
        return;
    executeProtected();
}
void MainWindow::projectContextMenu(const QPoint & p)
{
    QMenu menu(this);
    menu.addAction(QStringLiteral("Add Function..."), this, SLOT(addFunction()));
    menu.addAction(QStringLiteral("Add Folder..."), this, SLOT(addFunctionFolder()));
    menu.addAction(QStringLiteral("Rename..."), this, SLOT(rename()));
    menu.addAction(QStringLiteral("Delete"), this, SLOT(del()));
    menu.addSeparator();
    menu.addAction(QStringLiteral("Virtualization"), this, SLOT(virtualizationChecked()));
    menu.addAction(QStringLiteral("Mutation"), this, SLOT(mutationChecked()));
    menu.addAction(QStringLiteral("Ultra"), this, SLOT(ultraChecked()));
    menu.addAction(QStringLiteral("Exclude From Compilation"), this, SLOT(excludeFromCompilation()));
    menu.exec(m_projectTree->viewport()->mapToGlobal(p));
}
void MainWindow::scriptContextMenu(const QPoint & p)
{
    if (!m_scriptEdit || !m_scriptEdit->textEdit())
        return;
    QMenu *menu = m_scriptEdit->textEdit()->createStandardContextMenu();
    if (!menu)
        return;
    menu->addSeparator();
    menu->addAction(QStringLiteral("Find..."), this, SLOT(search()));
    menu->exec(m_scriptEdit->textEdit()->viewport()->mapToGlobal(p));
    delete menu;
}
void MainWindow::functionContextMenu(const QPoint & p)
{
    QMenu menu(this);
    menu.addAction(QStringLiteral("Virtualization"), this, SLOT(virtualizationChecked()));
    menu.addAction(QStringLiteral("Mutation"), this, SLOT(mutationChecked()));
    menu.addAction(QStringLiteral("Ultra"), this, SLOT(ultraChecked()));
    menu.addAction(QStringLiteral("Exclude From Compilation"), this, SLOT(excludeFromCompilation()));
    menu.addAction(QStringLiteral("Delete"), this, SLOT(functionDel()));
    menu.exec(m_projectTree->viewport()->mapToGlobal(p));
}
void MainWindow::loadFileFromHistory()
{
    if (m_recentFiles.isEmpty()) {
        logLine(QStringLiteral("No recent files"));
        return;
    }
    bool ok = false;
    const QString file = QInputDialog::getItem(this, QStringLiteral("Recent Files"),
        QStringLiteral("Project:"), m_recentFiles, 0, false, &ok);
    if (ok && !file.isEmpty())
        loadProjectFile(file);
}
void MainWindow::loadFileFromBoot()
{
    const QString file = QString::fromLocal8Bit(qgetenv("VMP_BOOT_PROJECT"));
    if (file.isEmpty() || !QFileInfo(file).exists()) {
        logLine(QStringLiteral("Boot project not specified or not found (VMP_BOOT_PROJECT)"));
        return;
    }
    loadProjectFile(file);
}
void MainWindow::addLicense()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("Add License"),
        QStringLiteral("Customer name:"), QLineEdit::Normal, QString(), &ok);
    if (ok && !name.trimmed().isEmpty())
        addLicenseNamed(name, QString());
}
void MainWindow::addFileFolder()
{
    addFolder();
}
void MainWindow::addFile()
{
    const QString file = QFileDialog::getOpenFileName(this, QStringLiteral("Add DLL"), QString(),
        QStringLiteral("DLL files (*.dll);;All files (*)"));
    if (file.isEmpty())
        return;
    addDllNamed(QFileInfo(file).completeBaseName(), file);
}
void MainWindow::createKeyPair()
{
#if defined(_WIN32)
    HCRYPTPROV prov = 0;
    HCRYPTKEY key = 0;
    if (!CryptAcquireContextW(&prov, Q_NULLPTR, Q_NULLPTR, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) {
        logLine(QStringLiteral("Create key pair failed: CryptAcquireContext error %1").arg(GetLastError()));
        return;
    }
    const DWORD bits = 2048;
    if (!CryptGenKey(prov, CALG_RSA_SIGN, (bits << 16) | CRYPT_EXPORTABLE, &key)) {
        logLine(QStringLiteral("Create key pair failed: CryptGenKey error %1").arg(GetLastError()));
        CryptReleaseContext(prov, 0);
        return;
    }
    DWORD blobLen = 0;
    CryptExportKey(key, 0, PRIVATEKEYBLOB, 0, Q_NULLPTR, &blobLen);
    QByteArray blob(static_cast<int>(blobLen), 0);
    const bool exported = CryptExportKey(key, 0, PRIVATEKEYBLOB, 0,
        reinterpret_cast<BYTE *>(blob.data()), &blobLen);
    CryptDestroyKey(key);
    CryptReleaseContext(prov, 0);
    if (!exported || blob.size() < 20) {
        logLine(QStringLiteral("Create key pair failed: CryptExportKey error %1").arg(GetLastError()));
        return;
    }
    const unsigned char *p = reinterpret_cast<const unsigned char *>(blob.constData());
    const DWORD magic = static_cast<DWORD>(p[8]) | (static_cast<DWORD>(p[9]) << 8)
        | (static_cast<DWORD>(p[10]) << 16) | (static_cast<DWORD>(p[11]) << 24);
    if (magic != 0x32415352u) {
        logLine(QStringLiteral("Create key pair failed: unexpected private key blob"));
        return;
    }
    const DWORD bitLen = static_cast<DWORD>(p[12]) | (static_cast<DWORD>(p[13]) << 8)
        | (static_cast<DWORD>(p[14]) << 16) | (static_cast<DWORD>(p[15]) << 24);
    const int modulusBytes = static_cast<int>(bitLen / 8);
    if (modulusBytes <= 0 || blob.size() < 20 + modulusBytes * 2) {
        logLine(QStringLiteral("Create key pair failed: truncated private key blob"));
        return;
    }
    const QByteArray pubExp(reinterpret_cast<const char *>(p + 16), 4);
    const QByteArray modulus(reinterpret_cast<const char *>(p + 20), modulusBytes);
    const QByteArray privExp(reinterpret_cast<const char *>(p + 20 + modulusBytes), modulusBytes);
    vmpcfg::LicenseManager &m = m_project.licenseManager;
    m.hasElement = true;
    m.populated = true;
    m.hasAlgorithm = true;
    m.algorithm = "RSA";
    m.hasBits = true;
    m.bits = static_cast<int>(bitLen);
    m.hasPublicExp = true;
    m.publicExp = vmpcfg::base64_encode(std::vector<std::uint8_t>(pubExp.constData(), pubExp.constData() + pubExp.size()));
    m.hasModulus = true;
    m.modulus = vmpcfg::base64_encode(std::vector<std::uint8_t>(modulus.constData(), modulus.constData() + modulus.size()));
    m.hasPrivateExp = true;
    m.privateExp = vmpcfg::base64_encode(std::vector<std::uint8_t>(privExp.constData(), privExp.constData() + privExp.size()));
    m_projectLoaded = true;
    populateTree();
    markModified();
    logLine(QStringLiteral("Created RSA key pair: %1 bits, modulus %2 bytes, private exponent %3 bytes")
            .arg(bitLen).arg(modulusBytes).arg(modulusBytes));
#else
    logLine(QStringLiteral("Create key pair failed: no platform key provider"));
#endif
}
void MainWindow::exportKeyPair()
{
    ExportKeyPairDialog dialog(this);
    dialog.exec();
}
void MainWindow::useOtherProject()
{
    open();
}
void MainWindow::importLicense()
{
    ImportLicenseDialog dialog(this);
    dialog.exec();
}
void MainWindow::importProject()
{
    open();
}
void MainWindow::examples()
{
    const QDir dir(QApplication::applicationDirPath() + QStringLiteral("/examples"));
    const QStringList files = dir.entryList(QStringList() << QStringLiteral("*.vmp"), QDir::Files);
    if (files.isEmpty()) {
        logLine(QStringLiteral("No example projects found in %1").arg(dir.absolutePath()));
        return;
    }
    loadProjectFile(dir.absoluteFilePath(files.first()));
}
void MainWindow::stackDecoder()
{
    StackDecoder dialog(this);
    dialog.exec();
}
void MainWindow::watermarks()
{
    WatermarksWindow dialog(this);
    dialog.exec();
}
void MainWindow::settings()
{
    SettingsDialog dialog(this);
    dialog.exec();
}
void MainWindow::showFile()
{
    if (m_filePath.isEmpty()) {
        logLine(QStringLiteral("No project file path"));
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(m_filePath).absolutePath()));
}
void MainWindow::logItemDoubleClicked(const QModelIndex & index)
{
    if (index.isValid())
        logLine(QStringLiteral("Log entry: %1").arg(index.data().toString()));
}
void MainWindow::functionItemDoubleClicked(const QModelIndex & index)
{
    if (index.isValid())
        logLine(QStringLiteral("Function: %1").arg(index.data().toString()));
}
void MainWindow::importItemDoubleClicked(const QModelIndex & index)
{
    if (index.isValid())
        logLine(QStringLiteral("Import: %1").arg(index.data().toString()));
}
void MainWindow::disasmItemDoubleClicked(const QModelIndex & index)
{
    if (index.isValid())
        logLine(QStringLiteral("Disassembly: %1").arg(index.data().toString()));
}
void MainWindow::goTo()
{
    if (!m_scriptEdit || !m_scriptEdit->textEdit())
        return;
    bool ok = false;
    const int line = QInputDialog::getInt(this, QStringLiteral("Go To Line"),
        QStringLiteral("Line:"), 1, 1, qMax(1, m_scriptEdit->textEdit()->blockCount()), 1, &ok);
    if (!ok)
        return;
    const QTextBlock block = m_scriptEdit->textEdit()->document()->findBlockByNumber(line - 1);
    if (block.isValid()) {
        QTextCursor cursor = m_scriptEdit->textEdit()->textCursor();
        cursor.setPosition(block.position());
        m_scriptEdit->textEdit()->setTextCursor(cursor);
        logLine(QStringLiteral("Go to line %1").arg(line));
    }
}
void MainWindow::search()
{
    bool ok = false;
    const QString text = QInputDialog::getText(this, QStringLiteral("Find"),
        QStringLiteral("Text:"), QLineEdit::Normal, m_findText, &ok);
    if (ok && !text.isEmpty())
        contextFind(text, true, false);
}
void MainWindow::contextFindNext()
{
    if (!m_findText.isEmpty())
        contextFind(m_findText, true, false);
}
void MainWindow::contextFindPrevious()
{
    if (!m_findText.isEmpty())
        contextFind(m_findText, false, false);
}
void MainWindow::contextFind(const QString & ttf, bool forward, bool incremental)
{
    if (ttf.isEmpty() || !m_scriptEdit || !m_scriptEdit->textEdit())
        return;
    m_findText = ttf;
    QTextDocument::FindFlags flags;
    if (!forward)
        flags |= QTextDocument::FindBackward;
    if (!incremental && !m_scriptEdit->textEdit()->find(ttf, flags))
        logLine(QStringLiteral("Search: not found: %1").arg(ttf));
}
void MainWindow::contextFindClosed()
{
    QWidget *widget = m_stack ? m_stack->currentWidget() : Q_NULLPTR;
    if (!widget && m_scriptEdit)
        widget = m_scriptEdit->textEdit();
    if (widget)
        widget->setFocus(Qt::OtherFocusReason);
}
void MainWindow::templatesShow()
{
    TemplatesWindow dialog(this);
    dialog.exec();
}
void MainWindow::templatesSave()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("Save Template"),
        QStringLiteral("Template name:"), QLineEdit::Normal, QStringLiteral("Template"), &ok);
    if (!ok || name.trimmed().isEmpty())
        return;
    vmpcfg::ProjectTemplate t;
    t.name = name.trimmed().toUtf8().constData();
    t.options = m_project.protection.options;
    t.vmSectionName = m_project.protection.vmCodeSectionName;
    m_project.templates.push_back(t);
    markModified();
    logLine(QStringLiteral("Template saved: %1 (options=0x%2)").arg(name).arg(t.options, 8, 16, QLatin1Char('0')));
}
void MainWindow::templatesEdit()
{
    TemplatesWindow dialog(this);
    dialog.exec();
}
void MainWindow::templateSelect()
{
    if (m_project.templates.empty()) {
        logLine(QStringLiteral("No templates in project"));
        return;
    }
    QStringList names;
    for (std::size_t i = 0; i < m_project.templates.size(); ++i)
        names << QString::fromUtf8(m_project.templates[i].name.c_str());
    bool ok = false;
    const QString name = QInputDialog::getItem(this, QStringLiteral("Select Template"),
        QStringLiteral("Template:"), names, 0, false, &ok);
    if (!ok)
        return;
    for (std::size_t i = 0; i < m_project.templates.size(); ++i) {
        if (QString::fromUtf8(m_project.templates[i].name.c_str()) == name) {
            m_project.protection.options = m_project.templates[i].options;
            if (!m_project.templates[i].vmSectionName.empty())
                m_project.protection.vmCodeSectionName = m_project.templates[i].vmSectionName;
            populateTree();
            markModified();
            logLine(QStringLiteral("Template applied: %1").arg(name));
            break;
        }
    }
}
void MainWindow::treeSectionClicked(int index)
{
    if (m_projectTree && index >= 0 && index < 2) {
        m_projectTree->resizeColumnToContents(index);
        logLine(QStringLiteral("Column %1 resized to %2").arg(index).arg(m_projectTree->columnWidth(index)));
    }
}
void MainWindow::recentFileContextMenu(const QPoint & p)
{
    QMenu menu(this);
    menu.addAction(QStringLiteral("Open"), this, SLOT(openRecentFile()));
    menu.addAction(QStringLiteral("Remove From List"), this, SLOT(removeRecentFile()));
    menu.exec(mapToGlobal(p));
}
void MainWindow::openRecentFile()
{
    loadFileFromHistory();
}
void MainWindow::removeRecentFile()
{
    if (m_recentFiles.isEmpty()) {
        logLine(QStringLiteral("No recent files to remove"));
        return;
    }
    bool ok = false;
    const QString file = QInputDialog::getItem(this, QStringLiteral("Remove Recent File"),
        QStringLiteral("Project:"), m_recentFiles, 0, false, &ok);
    if (!ok)
        return;
    m_recentFiles.removeAll(file);
    saveRecentFiles();
    logLine(QStringLiteral("Removed recent file: %1").arg(file));
}
void MainWindow::fileChanged(const QString & path)
{
    m_fileChanged = true;
    logLine(QStringLiteral("File changed: %1").arg(path));
}
void MainWindow::columnResized(int column, int oldWidth, int newWidth)
{
    Q_UNUSED(oldWidth);
    if (column >= 0 && column < 3) {
        m_columnWidths[column] = newWidth;
    }
}
