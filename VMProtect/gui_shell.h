#ifndef GUI_SHELL_H
#define GUI_SHELL_H
enum ShellCommand {
    CmdFileOpen = 1001,
    CmdFileSaveProject,
    CmdFileSaveProjectAs,
    CmdFileSaveLicensesAs,
    CmdFileClose,
    CmdFileRecentFiles,
    CmdFileExit,
    CmdEditUndo,
    CmdEditRedo,
    CmdEditCut,
    CmdEditCopy,
    CmdEditPaste,
    CmdEditSearch,
    CmdEditGoToAddress,
    CmdProjectAddFunction,
    CmdProjectAddFolder,
    CmdProjectAddLicense,
    CmdProjectAddFile,
    CmdProjectImportLicense,
    CmdProjectImportProtection,
    CmdProjectExportKeyPair,
    CmdProjectCompile,
    CmdProjectExecute,
    CmdToolsCalculator,
    CmdToolsTemplates,
    CmdToolsHomePage,
    CmdToolsDump,
    CmdOptionsSettings,
    CmdOptionsLanguage,
    CmdOptionsAutoSaveProject,
    CmdHelpHelp,
    CmdHelpExamples,
    CmdHelpAbout,
    CmdHelpAboutQt,
    CmdAboutAbout,
    CmdAboutHomePage
};
const char* windowClass();
const char* windowTitle();
const char* productName();
const char* productVersion();
const char* productBuild();
const char* copyrightText();
const char* homePageUrl();
#endif
