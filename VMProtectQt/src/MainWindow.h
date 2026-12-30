#pragma once
#include "qt_common.h"
#include "project_config.hpp"
class ScriptEdit;
class QTabWidget;
class QTreeWidget;
class QTreeWidgetItem;
class QTableWidget;
class QPlainTextEdit;
class QLabel;
class QStackedWidget;
class QLineEdit;
class QAction;
class QMenu;
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    enum NodeKind {
        NodeNone = 0,
        NodeRoot,
        NodeSetting,
        NodeFunction,
        NodeFunctionFolder,
        NodeLicense,
        NodeWatermark,
        NodeDll,
        NodeMessage,
        NodeScript
    };
    explicit MainWindow(QWidget *parent = Q_NULLPTR);
    virtual ~MainWindow();
public slots:
    void notify(NotificationType type, BaseObject* sender, const QString & message);
    void startProgress(const QString & caption, qulonglong max);
    void stepProgress(qulonglong value);
    void endStage();
    void projectFilterChanged();
    void projectItemChanged();
    void treeItemDoubleClicked(const QModelIndex & index);
    void open();
    void loadFile(const QString & filenameOrBundle);
    bool save();
    void saveAs();
    void saveLicenses();
    bool closeFile();
    void projectTabMoved();
    void scriptNotify(SCNotification* scn);
    void undo();
    void redo();
    void copy();
    void cut();
    void paste();
    void addFunction();
    void addFolder();
    void addFunctionFolder();
    void rename();
    void excludeFromCompilation();
    void mutationChecked();
    void virtualizationChecked();
    void ultraChecked();
    void block();
    void del();
    void homePage();
    void help();
    void about();
    void projectModified();
    void projectNodeRemoved(ProjectNode* node);
    void projectNodeUpdated(ProjectNode* node);
    void projectObjectRemoved(void* object);
    void compile();
    void execute();
    void executeOriginal();
    void executeProtected();
    void projectContextMenu(const QPoint & p);
    void scriptContextMenu(const QPoint & p);
    void functionContextMenu(const QPoint & p);
    void functionDel();
    void loadFileFromHistory();
    void loadFileFromBoot();
    void addLicense();
    void addFileFolder();
    void addFile();
    void createKeyPair();
    void exportKeyPair();
    void useOtherProject();
    void importLicense();
    void importProject();
    void examples();
    void stackDecoder();
    void watermarks();
    void settings();
    void showFile();
    void logItemDoubleClicked(const QModelIndex & index);
    void functionItemDoubleClicked(const QModelIndex & index);
    void importItemDoubleClicked(const QModelIndex & index);
    void disasmItemDoubleClicked(const QModelIndex & index);
    void goTo();
    void search();
    void contextFindNext();
    void contextFindPrevious();
    void contextFind(const QString & ttf, bool forward, bool incremental);
    void contextFindClosed();
    void scriptModeClicked();
    void templatesShow();
    void templatesSave();
    void templatesEdit();
    void templateSelect();
    void updateEditActions();
    void treeSectionClicked(int index);
    void recentFileContextMenu(const QPoint & p);
    void openRecentFile();
    void removeRecentFile();
    void fileChanged(const QString & path);
    void columnResized(int column, int oldWidth, int newWidth);
public:
    int loadedMessageCount() const;
    int imageResourceCount() const;
    void applyTheme(bool dark);
    bool loadProjectFile(const QString &filename);
    bool saveProjectTo(const QString &filename);
    bool compileProject();
    bool isProjectLoaded() const { return m_projectLoaded; }
    const vmpcfg::Project &project() const { return m_project; }
    QString currentFilePath() const { return m_filePath; }
    QString lastCompileOutput() const { return m_lastOutputPath; }
    QString lastCompileReport() const { return m_lastCompileReport; }
    int lastCompileOk() const { return m_lastCompileOk; }
    QStringList recentFiles() const { return m_recentFiles; }
    void setProjectFilterText(const QString &text);
    QStringList logLines() const;
    void logLine(const QString &line);
    bool addFunctionNamed(const QString &address, int compilationType = 0);
    bool addFolderNamed(const QString &name);
    bool addLicenseNamed(const QString &name, const QString &email);
    bool addWatermarkNamed(const QString &name);
    bool addDllNamed(const QString &name, const QString &fileName);
    bool renameNode(NodeKind kind, int index, const QString &newName);
    bool deleteNode(NodeKind kind, int index);
    bool setFunctionCompilation(int index, int compilationType);
    bool setFunctionIncluded(int index, bool included);
    NodeKind currentNodeKind() const;
    int currentNodeIndex() const;
    int functionCount() const;
    int treeTopLevelCount() const;
    QString resolveInputPath() const;
    QString resolveOutputPath() const;
    bool selectFirstFunction();
private:
    void buildUi();
    void populateTree();
    void addRecentFile(const QString &path);
    void saveRecentFiles();
    void refreshEditActions();
    void markModified();
    QString projectDir() const;
    static QString decodeOptionsSummary(quint32 raw, const vmpcfg::Project &project);
    static QString compilationName(int type);
    QTabWidget *m_tabs;
    QTreeWidget *m_projectTree;
    QTableWidget *m_messagesTable;
    QPlainTextEdit *m_log;
    QLabel *m_summary;
    ScriptEdit *m_scriptEdit;
    QLineEdit *m_filterEdit;
    QAction *m_compileAct;
    QAction *m_executeAct;
    QAction *m_executeOriginalAct;
    QAction *m_executeProtectedAct;
    QAction *m_saveAct;
    QAction *m_undoAct;
    QAction *m_redoAct;
    QAction *m_cutAct;
    QAction *m_copyAct;
    QAction *m_pasteAct;
    int m_columnWidths[3];
    int m_messageCount;
    int m_imageCount;
    QStackedWidget *m_stack;
    bool m_fileChanged;
    bool m_projectLoaded;
    vmpcfg::Project m_project;
    QString m_filePath;
    QString m_filterText;
    QString m_lastOutputPath;
    QString m_lastCompileReport;
    int m_lastCompileOk;
    QStringList m_recentFiles;
    QString m_findText;
};
