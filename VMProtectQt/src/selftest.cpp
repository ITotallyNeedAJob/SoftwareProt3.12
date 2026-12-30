#include "selftest.h"
#include "qt_common.h"
#include "vmp_core_targets.h"
#include "BoolProperty.h"
#include "CompilationTypeProperty.h"
#include "DateProperty.h"
#include "EnumProperty.h"
#include "FileNameProperty.h"
#include "StringProperty.h"
#include "ValueProperty.h"
#include "WatermarkProperty.h"
#include "CorePropertyManager.h"
#include "FunctionPropertyManager.h"
#include "SegmentPropertyManager.h"
#include "ImportPropertyManager.h"
#include "ResourcePropertyManager.h"
#include "WatermarkPropertyManager.h"
#include "LicensePropertyManager.h"
#include "InternalFilePropertyManager.h"
#include "AssemblyPropertyManager.h"
#include "PropertyManager.h"
#include "Property.h"
#include "AccordionWidget.h"
#include "SettingsDialog.h"
#include "LicenseDialog.h"
#include "TemplateSaveDialog.h"
#include "WatermarkDialog.h"
#include "ExportKeyPairDialog.h"
#include "ProgressDialog.h"
#include "SearchLineEdit.h"
#include "EnumEdit.h"
#include "StringListEdit.h"
#include "FindWidget.h"
#include "MessageDialog.h"
#include "GUILog.h"
#include "ScriptEdit.h"
#include "TemplatesWindow.h"
#include "MainWindow.h"
#include "BinEditor.h"
#include "AddressCalculator.h"
#include "StackDecoder.h"
#include "FunctionDialog.h"
#include "ImportLicenseDialog.h"
#include "WatermarksWindow.h"
#include "TreePropertyEditor.h"
#include "ButtonLineEdit.h"
#include "project_config.hpp"
#include "theme_win.h"
#include <QtCore/QSettings>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTreeView>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMenu>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QHeaderView>
#include <QtGui/QStandardItemModel>
#include <QtGui/QClipboard>
#include <QtGui/QTextCursor>
#include <QtGui/QTextDocument>
#include <QtCore/QDate>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QByteArray>
#include <cstdio>
#include <cstring>
namespace {
int g_fail = 0;
int g_pass = 0;
void check(bool ok, const char *name)
{
    if (ok) {
        ++g_pass;
    } else {
        ++g_fail;
        std::printf("SELFTEST FAIL %s\n", name);
    }
}
}
#define V312_TESTABLE(NAME) \
    class Test##NAME : public NAME { \
    public: \
        using NAME::NAME; \
        QModelIndex index(int r, int c, const QModelIndex & = QModelIndex()) const override { return (r >= 0 && c >= 0) ? createIndex(r, c) : QModelIndex(); } \
        QModelIndex parent(const QModelIndex &) const override { return QModelIndex(); } \
        int rowCount(const QModelIndex & = QModelIndex()) const override { return 0; } \
        int columnCount(const QModelIndex & = QModelIndex()) const override { return 0; } \
        QVariant data(const QModelIndex &, int = Qt::DisplayRole) const override { return QVariant(); } \
    };
V312_TESTABLE(CorePropertyManager)
V312_TESTABLE(FunctionPropertyManager)
V312_TESTABLE(SegmentPropertyManager)
V312_TESTABLE(ImportPropertyManager)
V312_TESTABLE(ResourcePropertyManager)
V312_TESTABLE(WatermarkPropertyManager)
V312_TESTABLE(LicensePropertyManager)
V312_TESTABLE(InternalFilePropertyManager)
V312_TESTABLE(AssemblyPropertyManager)
V312_TESTABLE(PropertyManager)
V312_TESTABLE(AddressCalculator)
int runV312G04SelfTest()
{
    {
        BoolProperty p;
        int vc = 0, ch = 0;
        QObject::connect(&p, &BoolProperty::valueChanged, [&vc](bool) { ++vc; });
        QObject::connect(&p, &Property::changed, [&ch](Property *) { ++ch; });
        p.editorChanged(true);
        check(p.value() && vc == 1 && ch == 1, "BoolProperty.editorChanged first");
        p.editorChanged(true);
        check(vc == 1 && ch == 1, "BoolProperty.editorChanged unchanged");
    }
    {
        int vc = 0;
        EnumProperty p;
        QObject::connect(&p, &EnumProperty::valueChanged, [&vc](int v) { if (v == 7) ++vc; });
        p.editorChanged(7);
        p.editorChanged(9);
        check(p.value() == 9 && vc == 1, "EnumProperty.editorChanged");
    }
    {
        int vc = 0;
        ValueProperty p;
        QObject::connect(&p, &ValueProperty::valueChanged, [&vc](int) { ++vc; });
        p.editorChanged(42);
        check(p.value() == 42 && vc == 1, "ValueProperty.editorChanged");
    }
    {
        int vc = 0;
        CompilationTypeProperty p;
        QObject::connect(&p, &CompilationTypeProperty::valueChanged, [&vc](CompilationType) { ++vc; });
        p.editorChanged(2);
        check(p.value() == 2 && vc == 1, "CompilationTypeProperty.editorChanged");
    }
    {
        DateProperty p;
        int vc = 0;
        QObject::connect(&p, &DateProperty::valueChanged, [&vc](const QDate &) { ++vc; });
        p.editorChanged(QDate(2026, 12, 29));
        p.editorChanged(QDate(2026, 12, 29));
        check(p.value() == QDate(2026, 12, 29) && vc == 1, "DateProperty.editorChanged");
    }
    {
        StringProperty p;
        int vc = 0;
        QObject::connect(&p, &StringProperty::valueChanged, [&vc](const QString &) { ++vc; });
        p.editorChanged(QStringLiteral("abc"));
        check(p.value() == QStringLiteral("abc") && vc == 1, "StringProperty.editorChanged");
    }
    {
        FileNameProperty p;
        int vc = 0;
        QObject::connect(&p, &FileNameProperty::valueChanged, [&vc](const QString &) { ++vc; });
        p.editorChanged(QStringLiteral("x.dll"));
        check(p.value() == QStringLiteral("x.dll") && vc == 1, "FileNameProperty.editorChanged");
    }
    {
        WatermarkProperty p;
        int vc = 0;
        QObject::connect(&p, &WatermarkProperty::valueChanged, [&vc](const QString &) { ++vc; });
        p.editorChanged(QStringLiteral("w"));
        check(p.value() == QStringLiteral("w") && vc == 1, "WatermarkProperty.editorChanged");
    }
    {
        CoreObject target;
        BoolProperty vmProp;
        TestCorePropertyManager mgr;
        mgr.attachTarget(&target, &vmProp);
        mgr.memoryProtectionChanged(true);
        check((target.flags() & 4096u) != 0, "Core.memoryProtectionChanged set");
        mgr.memoryProtectionChanged(false);
        check((target.flags() & 4096u) == 0, "Core.memoryProtectionChanged clear");
        mgr.importProtectionChanged(true);
        mgr.resourceProtectionChanged(true);
        mgr.packOutputFileChanged(true);
        mgr.cetCompatibleChanged(true);
        mgr.detectioncpVMToolsChanged(true);
        mgr.stripDebugInfoChanged(true);
        mgr.stripRelocationsChanged(true);
        const quint32 expect = 512u | 0x10000u | 256u | 0x100000u | 2048u | 0x40000u | 0x8000u;
        check((target.flags() & expect) == expect, "Core flag masks");
        mgr.detectionDebuggerChanged(2);
        check((target.flags() & 1024u) != 0 && (target.flags() & 0x20000u) != 0, "Core.detectionDebugger 2");
        mgr.detectionDebuggerChanged(1);
        check((target.flags() & 1024u) != 0 && (target.flags() & 0x20000u) == 0, "Core.detectionDebugger 1");
        mgr.detectionDebuggerChanged(0);
        check((target.flags() & (1024u | 0x20000u)) == 0, "Core.detectionDebugger 0");
        mgr.watermarkNameChanged(QStringLiteral("w"));
        mgr.hwidChanged(QStringLiteral("h"));
        mgr.outputFileChanged(QStringLiteral("o"));
        mgr.vmSectionNameChanged(QStringLiteral("s"));
        mgr.messageDebuggerFoundChanged(QStringLiteral("m0"));
        mgr.messageVMToolsFoundChanged(QStringLiteral("m1"));
        mgr.messageFileCorruptedChanged(QStringLiteral("m2"));
        mgr.messageSerialNumberRequiredChanged(QStringLiteral("m3"));
        mgr.messageHWIDMismatchedChanged(QStringLiteral("m4"));
        mgr.licenseDataFileNameChanged(QStringLiteral("l"));
        mgr.activationServerChanged(QStringLiteral("a"));
        check(target.watermarkName() == QStringLiteral("w") && target.hwid() == QStringLiteral("h")
              && target.outputFile() == QStringLiteral("o") && target.vmSectionName() == QStringLiteral("s")
              && target.message(0) == QStringLiteral("m0") && target.message(4) == QStringLiteral("m4")
              && target.licenseDataFileName() == QStringLiteral("l")
              && target.activationServer() == QStringLiteral("a"), "Core string setters");
        mgr.vmComplexityChanged(5);
        mgr.vmInstancesChanged(3);
        check(target.vmComplexity() == 5 && target.vmInstances() == 3, "Core vmComplexity/vmInstances");
        int vc = 0, ch = 0;
        QObject::connect(&vmProp, &BoolProperty::valueChanged, [&vc](bool) { ++vc; });
        QObject::connect(&vmProp, &Property::changed, [&ch](Property *) { ++ch; });
        mgr.vmVersionChanged(1);
        check(vmProp.value() && target.vmVersion() == 1 && vc == 1 && ch == 1, "Core.vmVersionChanged 1");
        mgr.vmVersionChanged(1);
        check(vc == 1 && ch == 1, "Core.vmVersionChanged unchanged");
    }
    {
        FunctionObject t; TestFunctionPropertyManager m; m.attachTarget(&t);
        m.compilationTypeChanged(static_cast<CompilationType>(2));
        check(t.compilationTypeEnabled() && t.compilationType() == 2, "FunctionPropertyManager.compilationType");
        m.compilationTypeChanged(static_cast<CompilationType>(0xff));
        check(!t.compilationTypeEnabled(), "FunctionPropertyManager.compilationType 0xff");
        m.lockToKeyChanged(true);
        check((t.flags() & (1u << 13)) != 0, "FunctionPropertyManager.lockToKey set");
        m.lockToKeyChanged(false);
        check((t.flags() & (1u << 13)) == 0, "FunctionPropertyManager.lockToKey clear");
        m.complexityChanged(6);
        check(t.complexity() == 6, "FunctionPropertyManager.complexity");
    }
    {
        SegmentObject t; TestSegmentPropertyManager m; m.attachTarget(&t);
        m.excludedFromPackingChanged(true);
        m.excludedFromMemoryProtectionChanged(true);
        check(t.excludedFromPacking() && t.excludedFromMemoryProtection(), "SegmentPropertyManager");
    }
    {
        ImportObject t; TestImportPropertyManager m; m.attachTarget(&t);
        m.excludedFromProtectionChanged(true);
        check(t.excludedFromProtection(), "ImportPropertyManager");
    }
    {
        ResourceObject t; TestResourcePropertyManager m; m.attachTarget(&t);
        m.excludedFromPackingChanged(true);
        check(t.excludedFromPacking(), "ResourcePropertyManager");
    }
    {
        WatermarkObject t; TestWatermarkPropertyManager m; m.attachTarget(&t);
        m.nameChanged(QStringLiteral("n"));
        m.blockedChanged(true);
        check(t.name() == QStringLiteral("n") && t.blocked(), "WatermarkPropertyManager blocked(true)->true");
        m.blockedChanged(false);
        check(!t.blocked(), "WatermarkPropertyManager blocked(false)->false");
    }
    {
        LicenseObject t; TestLicensePropertyManager m; m.attachTarget(&t);
        m.nameChanged(QStringLiteral("n"));
        m.emailChanged(QStringLiteral("e"));
        m.orderChanged(QStringLiteral("o"));
        m.commentsChanged(QStringLiteral("c"));
        m.dateChanged(QDate(2026, 12, 29));
        m.blockedChanged(true);
        check(t.name() == QStringLiteral("n") && t.email() == QStringLiteral("e")
              && t.order() == QStringLiteral("o") && t.comments() == QStringLiteral("c")
              && t.date().year == 2026 && t.date().month == 12 && t.date().day == 29
              && t.blocked(), "LicensePropertyManager");
    }
    {
        InternalFileObject t; TestInternalFilePropertyManager m; m.attachTarget(&t);
        m.nameChanged(QStringLiteral("n"));
        m.fileNameChanged(QStringLiteral("f"));
        m.actionChanged(7);
        check(t.name() == QStringLiteral("n") && t.fileName() == QStringLiteral("f") && t.action() == 7,
              "InternalFilePropertyManager");
    }
    {
        AssemblyObject t; TestAssemblyPropertyManager m; m.attachTarget(&t);
        m.nameChanged(QStringLiteral("n"));
        m.fileNameChanged(QStringLiteral("f"));
        check(t.name() == QStringLiteral("n") && t.fileName() == QStringLiteral("f"),
              "AssemblyPropertyManager");
    }
    {
        Property a, b;
        QVector<Property *> rows;
        rows << &a << &b;
        TestPropertyManager m;
        m.setPropertyRows(&rows);
        QModelIndex top, bottom;
        int changed = 0;
        QObject::connect(&m, &QAbstractItemModel::dataChanged,
                         [&](const QModelIndex &t, const QModelIndex &bt, const QVector<int> &) {
                             top = t; bottom = bt; ++changed;
                         });
        m.slotPropertyChanged(&b);
        check(m.indexForProperty(&b).row() == 1 && changed == 1 && top.row() == 1
              && top.column() == 0 && bottom.column() == 1, "PropertyManager.slotPropertyChanged");
        m.slotPropertyChanged(Q_NULLPTR);
        check(!m.indexForProperty(Q_NULLPTR).isValid(), "PropertyManager.indexForProperty null");
    }
    {
        LicenseDialog d;
        QLineEdit nameEdit, emailEdit, serialNameEdit, serialEmailEdit, hwidEdit;
        QCheckBox serialNameCheck, serialEmailCheck, hwidCheck, expCheck, timeCheck, buildCheck, userCheck;
        QString userData = QStringLiteral("u");
        d.bindWidgets(&nameEdit, &emailEdit, &serialNameCheck, &serialNameEdit,
                      &serialEmailCheck, &serialEmailEdit, &hwidCheck, &hwidEdit,
                      &expCheck, &timeCheck, &buildCheck, &userCheck, &userData);
        nameEdit.setText(QStringLiteral("Alice"));
        d.nameChanged();
        check(serialNameEdit.text() == QStringLiteral("Alice"), "LicenseDialog.nameChanged");
        d.serialNameChanged();
        check(serialNameCheck.isChecked(), "LicenseDialog.serialNameChanged non-empty");
        serialNameEdit.clear();
        d.serialNameChanged();
        check(!serialNameCheck.isChecked(), "LicenseDialog.serialNameChanged empty");
        emailEdit.setText(QStringLiteral("a@b.c"));
        d.emailChanged();
        check(serialEmailEdit.text() == QStringLiteral("a@b.c"), "LicenseDialog.emailChanged");
        d.serialEmailChanged();
        check(serialEmailCheck.isChecked(), "LicenseDialog.serialEmailChanged");
        hwidEdit.setText(QStringLiteral("HW"));
        d.HWIDChanged();
        check(hwidCheck.isChecked(), "LicenseDialog.HWIDChanged");
        d.expirationDateChanged();
        d.timeLimitChanged();
        d.maxBuildDateChanged();
        check(expCheck.isChecked() && timeCheck.isChecked() && buildCheck.isChecked(),
              "LicenseDialog date/time checks");
        d.userDataChanged();
        check(userCheck.isChecked(), "LicenseDialog.userDataChanged");
    }
    {
        SettingsDialog d;
        QComboBox themeCombo, langCombo;
        QCheckBox opt;
        themeCombo.addItems(QStringList() << QStringLiteral("System") << QStringLiteral("Light") << QStringLiteral("Dark"));
        langCombo.addItems(QStringList() << QStringLiteral("English") << QStringLiteral("German"));
        VmpSettings::instance().languages() = QStringList() << QStringLiteral("English") << QStringLiteral("German");
        d.bindWidgets(&themeCombo, &langCombo, &opt);
        themeCombo.setCurrentIndex(2);
        langCombo.setCurrentIndex(1);
        opt.setChecked(true);
        d.okButtonClicked();
        check(VmpSettings::instance().theme() == 2 && VmpSettings::instance().language() == QStringLiteral("German")
              && VmpSettings::instance().option() && d.result() == QDialog::Accepted,
              "SettingsDialog.okButtonClicked");
        VmpSettings::instance().setSystemDark(false);
        d.themeChanged(0);
        check(d.styleSheet().size() > 0,
              "SettingsDialog.themeChanged system-light stylesheet loaded");
        VmpSettings::instance().setSystemDark(true);
        d.themeChanged(0);
        check(d.styleSheet().size() > 0, "SettingsDialog.themeChanged system-dark stylesheet loaded");
        QFile lightFile(QStringLiteral(":/light.qss"));
        QFile darkFile(QStringLiteral(":/dark.qss"));
        const bool filesOpen = lightFile.open(QIODevice::ReadOnly | QIODevice::Text) && darkFile.open(QIODevice::ReadOnly | QIODevice::Text);
        const QString lightText = filesOpen ? QString::fromUtf8(lightFile.readAll()) : QString();
        const QString darkText = filesOpen ? QString::fromUtf8(darkFile.readAll()) : QString();
        check(filesOpen && !lightText.isEmpty() && !darkText.isEmpty()
              && vmpThemeStyleSheet(false) == lightText && vmpThemeStyleSheet(true) == darkText
              && lightText != darkText,
              "theme style sheets load real qrc dark/light resources");
        const QSettings personalize(QStringLiteral("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"), QSettings::NativeFormat);
        const bool registryDark = (personalize.value(QStringLiteral("AppsUseLightTheme"), 1).toInt() == 0);
        check(vmpSystemPrefersDark() == registryDark, "system dark preference matches AppsUseLightTheme registry value");
    }
    {
        AccordionWidget w;
        QLabel label;
        QPushButton b0, b1, b2;
        b0.setCheckable(true); b1.setCheckable(true); b2.setCheckable(true);
        QVector<QAbstractButton *> buttons;
        buttons << &b0 << &b1 << &b2;
        w.setButtons(buttons, &label);
        int changed = 0, last = -9;
        QObject::connect(&w, &AccordionWidget::currentChanged, [&](int i) { ++changed; last = i; });
        w.setCurrentIndex(1);
        check(b1.isChecked() && !b0.isChecked() && !b2.isChecked() && label.text() == QStringLiteral("1")
              && changed == 1 && last == 1, "AccordionWidget.setCurrentIndex");
        w.setCurrentIndex(1);
        check(changed == 1, "AccordionWidget.setCurrentIndex unchanged");
        w.setCurrentIndex(3);
        check(changed == 1 && last == 1, "AccordionWidget.setCurrentIndex out of range");
        w.setCurrentIndex(-1);
        check(!b1.isChecked() && changed == 2 && last == -1, "AccordionWidget.setCurrentIndex -1");
    }
    {
        EnumEdit e;
        e.addItems(QStringList() << QStringLiteral("a") << QStringLiteral("b") << QStringLiteral("c"));
        e.setCurrentIndex(0);
        e.editDoubleClicked();
        check(e.currentIndex() == 1, "EnumEdit.editDoubleClicked 0->1");
        e.editDoubleClicked();
        check(e.currentIndex() == 2, "EnumEdit.editDoubleClicked 1->2");
        e.editDoubleClicked();
        check(e.currentIndex() == 0, "EnumEdit.editDoubleClicked 2->0 wrap");
    }
    {
        StringListEdit e;
        QString got;
        QObject::connect(&e, &StringListEdit::textChanged, [&](const QString &s) { got = s; });
        e.setPlainText(QStringLiteral("hello"));
        e.slotTextChanged();
        check(got == QStringLiteral("hello"), "StringListEdit.slotTextChanged");
    }
    {
        FindWidget f;
        QLineEdit edit;
        QPushButton next, prev;
        next.setEnabled(false); prev.setEnabled(false);
        f.bindWidgets(&edit, &next, &prev);
        f.updateButtons();
        check(!next.isEnabled() && !prev.isEnabled(), "FindWidget.updateButtons empty");
        edit.setText(QStringLiteral("abc"));
        f.updateButtons();
        check(next.isEnabled() && prev.isEnabled(), "FindWidget.updateButtons non-empty");
        QString got; bool fw = false, inc = false;
        QObject::connect(&f, &FindWidget::find, [&](const QString &t, bool a, bool b) { got = t; fw = a; inc = b; });
        f.textChanged(QStringLiteral("needle"));
        check(got == QStringLiteral("needle") && fw && inc, "FindWidget.textChanged -> find(text,true,true)");
    }
    {
        TemplateSaveDialog d;
        QLineEdit edit;
        QPushButton ok;
        d.bindWidgets(&edit, &ok);
        d.nameChanged();
        check(!ok.isEnabled(), "TemplateSaveDialog.nameChanged empty");
        edit.setText(QStringLiteral("t"));
        d.nameChanged();
        check(ok.isEnabled(), "TemplateSaveDialog.nameChanged non-empty");
    }
    {
        WatermarkDialog d;
        QPushButton ok;
        QLineEdit edit;
        QString src;
        d.bindWidgets(&ok, &edit, &src);
        d.changed();
        check(!ok.isEnabled(), "WatermarkDialog.changed empty");
        edit.setText(QStringLiteral("n"));
        d.changed();
        check(!ok.isEnabled(), "WatermarkDialog.changed source empty");
        src = QStringLiteral("s");
        d.changed();
        check(ok.isEnabled(), "WatermarkDialog.changed both");
    }
    {
        ProgressDialog d;
        QProgressBar bar;
        QLabel label;
        d.bindWidgets(&bar, &label);
        d.startProgress(QStringLiteral("Working"), 100);
        check(label.text() == QStringLiteral("Working") && bar.maximum() == 100 && bar.value() == 0,
              "ProgressDialog.startProgress");
        d.stepProgress(15);
        d.stepProgress(5);
        check(bar.value() == 20, "ProgressDialog.stepProgress");
    }
    {
        SearchLineEdit e;
        QPushButton btn;
        e.bindButton(&btn);
        e.updateButton(QString());
        const qint64 searchKey = btn.icon().cacheKey();
        e.updateButton(QStringLiteral("x"));
        const qint64 cancelKey = btn.icon().cacheKey();
        check(searchKey != 0 && cancelKey != 0 && searchKey != cancelKey, "SearchLineEdit.updateButton icon swap");
    }
    {
        ExportKeyPairDialog d;
        QPlainTextEdit out;
        out.setPlainText(QStringLiteral("KEYDATA"));
        d.bindWidgets(&out);
        QApplication::clipboard()->clear();
        d.copyClicked();
        check(QApplication::clipboard()->text() == QStringLiteral("KEYDATA"), "ExportKeyPairDialog.copyClicked");
    }
    {
        MessageDialog d;
        QDialogButtonBox box(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        d.bindWidgets(&box);
        QPushButton *ok = box.button(QDialogButtonBox::Ok);
        d.buttonClicked(ok);
        check(d.result() == QDialogButtonBox::Ok, "MessageDialog.buttonClicked Ok");
    }
    {
        GUILog log;
        check(!log.isCancelled(), "GUILog initial");
        log.cancel();
        check(log.isCancelled(), "GUILog.cancel");
    }
    {
        ScriptEdit e;
        e.setText(QStringLiteral("alpha beta"));
        QPlainTextEdit *te = e.textEdit();
        check(te != Q_NULLPTR && e.text() == QStringLiteral("alpha beta"),
              "ScriptEdit is backed by a real QPlainTextEdit");
        te->moveCursor(QTextCursor::End);
        te->insertPlainText(QStringLiteral(" gamma"));
        check(e.text() == QStringLiteral("alpha beta gamma") && e.isModified(),
              "ScriptEdit insert marks document modified");
        e.undo();
        check(e.text() == QStringLiteral("alpha beta"), "ScriptEdit.undo reverts insert");
        e.redo();
        check(e.text() == QStringLiteral("alpha beta gamma"), "ScriptEdit.redo reapplies insert");
        QTextCursor cursor = te->textCursor();
        cursor.setPosition(0);
        cursor.setPosition(5, QTextCursor::KeepAnchor);
        te->setTextCursor(cursor);
        QApplication::clipboard()->clear();
        e.copy();
        check(QApplication::clipboard()->text() == QStringLiteral("alpha"), "ScriptEdit.copy fills clipboard");
        e.cut();
        check(e.text() == QStringLiteral(" beta gamma"), "ScriptEdit.cut removes selection");
        e.paste();
        check(e.text() == QStringLiteral("alpha beta gamma"), "ScriptEdit.paste restores text");
        char buffer[64];
        std::memset(buffer, 0, sizeof(buffer));
        const long n = e.send(2182, sizeof(buffer), reinterpret_cast<qintptr>(buffer));
        check(n == 16 && std::strcmp(buffer, "alpha beta gamma") == 0, "ScintillaEditBase.send SCI_GETTEXT");
        check(e.send(2006, 0, 0) == 16, "ScintillaEditBase.send SCI_GETLENGTH");
        e.send(2014, 0, 0);
        check(!e.isModified(), "ScintillaEditBase.send SCI_SETSAVEPOINT clears modify flag");
    }
    {
        TemplatesWindow unbound;
        unbound.contextMenuRequested(QPoint(1, 2));
        unbound.renameClicked();
        check(unbound.currentIndexRow() == -1, "TemplatesWindow unbound slots are safe no-ops");
        QStandardItemModel model;
        model.appendRow(new QStandardItem(QStringLiteral("Template A")));
        model.appendRow(new QStandardItem(QStringLiteral("Template B")));
        QTreeView view;
        view.setModel(&model);
        QMenu menu;
        TemplatesWindow w;
        w.bindWidgets(&view, &menu);
        view.setCurrentIndex(model.index(0, 0));
        w.templateIndexChanged();
        check(w.currentIndexRow() == 0 && w.windowTitle().contains(QStringLiteral("Template A")),
              "TemplatesWindow.templateIndexChanged tracks current row");
        w.renameClicked();
        view.setCurrentIndex(model.index(1, 0));
        w.delClicked();
        check(model.rowCount() == 1 && model.index(0, 0).data().toString() == QStringLiteral("Template A")
              && w.currentIndexRow() == -1, "TemplatesWindow.delClicked removes current template row");
    }
    {
        BinEditor bin;
        const QByteArray original = QByteArray::fromHex("0011223344556677");
        bin.setData(original);
        bin.selectAll();
        QApplication::clipboard()->clear();
        bin.copy();
        check(QApplication::clipboard()->text() == QStringLiteral("0011223344556677"),
              "BinEditor.copy writes selected bytes as hex");
        bin.cut();
        check(bin.data().isEmpty() && bin.canUndo(), "BinEditor.cut clears selection and records undo");
        bin.undo();
        check(bin.data() == original && bin.canRedo(), "BinEditor.undo restores bytes");
        bin.redo();
        check(bin.data().isEmpty(), "BinEditor.redo clears bytes again");
        QApplication::clipboard()->setText(QStringLiteral("4142 43"));
        bin.setData(QByteArray());
        bin.paste();
        check(bin.data() == QByteArray("ABC"), "BinEditor.paste inserts decoded hex from clipboard");
        bin.undo();
        check(bin.data().isEmpty(), "BinEditor.undo reverts paste");
    }
    {
        TestAddressCalculator calc;
        calc.addressChanged(QStringLiteral("0x12345678"));
        check(calc.segment() == 0x1234 && calc.offset() == 0x5678 && calc.address() == 0x12345678ULL,
              "AddressCalculator.addressChanged splits segment/offset");
        calc.offsetChanged(QStringLiteral("0x100"));
        check(calc.address() == 0x12340100ULL, "AddressCalculator.offsetChanged recomputes address");
        calc.segmentChanged(0x10);
        check(calc.address() == 0x100100ULL && calc.segment() == 0x10, "AddressCalculator.segmentChanged recomputes address");
        quint64 parsed = 0;
        check(AddressCalculator::parseNumber(QStringLiteral("12:34"), parsed) && parsed == 0x120034ULL,
              "AddressCalculator.parseNumber segment:offset");
    }
    {
        StackDecoder d;
        QLineEdit fileEdit;
        QPlainTextEdit input, output;
        QPushButton decodeButton;
        d.bindWidgets(&fileEdit, &input, &output, &decodeButton);
        input.setPlainText(QStringLiteral("48 65 6C 6C 6F"));
        d.decode();
        check(d.decodedText().contains(QStringLiteral("48 65 6c 6c 6f"))
              && d.decodedText().contains(QStringLiteral("Hello")),
              "StackDecoder.decode renders hex and strings");
        input.setPlainText(QStringLiteral("0g"));
        d.decode();
        check(d.decodedText().contains(QStringLiteral("Invalid hex input")), "StackDecoder.decode rejects bad hex");
    }
    {
        ImportLicenseDialog d;
        QLineEdit serial;
        QLabel status;
        QPushButton ok;
        d.bindWidgets(&serial, &status, &ok);
        serial.setText(QStringLiteral("short"));
        d.serialChanged();
        check(!ok.isEnabled() && status.text().contains(QStringLiteral("Invalid")),
              "ImportLicenseDialog.serialChanged rejects short serial");
        serial.setText(QStringLiteral("QUJDREVGR0hJSktMTU5PUFFSU1RVVldYWVo="));
        d.serialChanged();
        check(ok.isEnabled() && status.text().contains(QStringLiteral("OK")),
              "ImportLicenseDialog.serialChanged accepts valid serial");
    }
    {
        FunctionDialog d;
        QLineEdit filter;
        QTreeWidget tree;
        QComboBox combo;
        combo.addItems(QStringList() << QStringLiteral("Virtualization") << QStringLiteral("Mutation") << QStringLiteral("Ultra"));
        QStackedWidget sections;
        sections.addWidget(new QLabel(QStringLiteral("0")));
        sections.addWidget(new QLabel(QStringLiteral("1")));
        QPushButton ok;
        tree.addTopLevelItem(new QTreeWidgetItem(QStringList() << QStringLiteral("0x401000") << QStringLiteral("main")));
        tree.addTopLevelItem(new QTreeWidgetItem(QStringList() << QStringLiteral("0x402000") << QStringLiteral("other")));
        d.bindWidgets(&filter, &tree, &combo, &sections, &ok);
        filter.setText(QStringLiteral("main"));
        d.functionsFilterChanged();
        check(!tree.topLevelItem(0)->isHidden() && tree.topLevelItem(1)->isHidden(),
              "FunctionDialog.functionsFilterChanged hides non-matching functions");
        d.sectionClicked(1);
        check(d.section() == 1 && sections.currentIndex() == 1, "FunctionDialog.sectionClicked switches section");
        tree.setCurrentItem(tree.topLevelItem(0));
        combo.setCurrentIndex(2);
        d.compilationTypeChanged(2);
        check(d.compilationType() == 2 && tree.topLevelItem(0)->text(1) == QStringLiteral("Ultra"),
              "FunctionDialog.compilationTypeChanged updates current function row");
        d.okButtonClicked();
        check(d.result() == QDialog::Accepted, "FunctionDialog.okButtonClicked accepts");
    }
    {
        WatermarksWindow unbound;
        unbound.contextMenuRequested(QPoint(1, 2));
        unbound.renameClicked();
        check(unbound.watermarkCount() == 0, "WatermarksWindow unbound slots are safe no-ops");
        WatermarksWindow w;
        w.addClicked();
        check(w.watermarkCount() == 1 && w.currentName() == QStringLiteral("Watermark 1"),
              "WatermarksWindow.addClicked adds a watermark");
        w.blockClicked();
        check(w.findChild<QListWidget *>(QStringLiteral("watermarkList"))->item(0)->text().contains(QStringLiteral("[blocked]")),
              "WatermarksWindow.blockClicked marks current watermark blocked");
        w.findChild<QListWidget *>(QStringLiteral("watermarkList"))->item(0)->setText(QStringLiteral("Renamed"));
        check(w.currentName() == QStringLiteral("Renamed"), "WatermarksWindow inline rename updates node name");
        w.addClicked();
        w.delClicked();
        check(w.watermarkCount() == 1, "WatermarksWindow.delClicked removes current watermark");
        w.scanButtonClicked();
        check(w.statusText().contains(QStringLiteral("Scanned")) && w.scanCount() >= 0,
              "WatermarksWindow.scanButtonClicked scans folder");
        w.findChild<QLineEdit *>(QStringLiteral("processEdit"))->clear();
        w.processButtonClicked();
        check(w.statusText().contains(QStringLiteral("not specified")),
              "WatermarksWindow.processButtonClicked reports missing process");
        w.okButtonClicked();
        check(w.result() == QDialog::Accepted, "WatermarksWindow.okButtonClicked accepts with selection");
    }
    {
        TemplateSaveDialog d;
        QLineEdit edit;
        QPushButton ok;
        d.bindWidgets(&edit, &ok);
        d.okButtonClicked();
        check(d.result() != QDialog::Accepted, "TemplateSaveDialog.okButtonClicked rejects empty name");
        edit.setText(QStringLiteral("t"));
        d.okButtonClicked();
        check(d.result() == QDialog::Accepted, "TemplateSaveDialog.okButtonClicked accepts named template");
    }
    {
        LicenseDialog d;
        QLineEdit nameEdit, emailEdit, serialNameEdit, serialEmailEdit, hwidEdit;
        QCheckBox serialNameCheck, serialEmailCheck, hwidCheck, expCheck, timeCheck, buildCheck, userCheck;
        QString userData;
        d.bindWidgets(&nameEdit, &emailEdit, &serialNameCheck, &serialNameEdit,
                      &serialEmailCheck, &serialEmailEdit, &hwidCheck, &hwidEdit,
                      &expCheck, &timeCheck, &buildCheck, &userCheck, &userData);
        d.okButtonClicked();
        check(d.result() != QDialog::Accepted, "LicenseDialog.okButtonClicked rejects empty name/email");
        nameEdit.setText(QStringLiteral("Alice"));
        d.okButtonClicked();
        check(d.result() == QDialog::Accepted, "LicenseDialog.okButtonClicked accepts name");
    }
    {
        WatermarkDialog d;
        QPushButton ok;
        QLineEdit edit;
        QString src;
        d.bindWidgets(&ok, &edit, &src);
        edit.setText(QStringLiteral("n"));
        d.generateClicked();
        check(src.size() == 32, "WatermarkDialog.generateClicked produces 32 hex chars");
        check(ok.isEnabled(), "WatermarkDialog.generateClicked enables OK via changed()");
        d.okButtonClicked();
        check(d.result() == QDialog::Accepted, "WatermarkDialog.okButtonClicked accepts valid dialog");
    }
    {
        ProgressDialog d;
        QProgressBar bar;
        QLabel label;
        d.bindWidgets(&bar, &label);
        d.notify(static_cast<NotificationType>(2), Q_NULLPTR, QStringLiteral("Compile error"));
        check(label.text() == QStringLiteral("Compile error")
              && d.windowTitle().contains(QStringLiteral("Compile error")),
              "ProgressDialog.notify surfaces error message");
    }
    {
        Property a, b;
        QVector<Property *> rows;
        rows << &a << &b;
        TestPropertyManager m;
        m.setPropertyRows(&rows);
        m.slotPropertyDestroyed(&a);
        check(rows.size() == 1 && rows.at(0) == &b, "PropertyManager.slotPropertyDestroyed removes row");
        TreePropertyEditor editor;
        QStandardItemModel model;
        model.appendRow(new QStandardItem(QStringLiteral("row")));
        editor.setModel(&model);
        editor.dataChanged(model.index(0, 0), model.index(0, 0));
        check(editor.model() == &model && editor.viewport() != Q_NULLPTR,
              "TreePropertyEditor.dataChanged updates viewport for valid index");
    }
    {
        ExportKeyPairDialog d;
        QPlainTextEdit out;
        out.setPlainText(QStringLiteral("KEYDATA"));
        d.bindWidgets(&out);
        d.formatChanged(0);
        check(out.toPlainText().contains(QStringLiteral("-----BEGIN")), "ExportKeyPairDialog.formatChanged PEM format");
        d.formatChanged(1);
        check(!out.toPlainText().contains(QStringLiteral("-----BEGIN"))
              && out.toPlainText().contains(QStringLiteral("KEYDATA")),
              "ExportKeyPairDialog.formatChanged raw format");
    }
    {
        ButtonLineEdit edit;
        SearchLineEdit search;
        QPushButton btn;
        search.bindButton(&btn);
        int finished = 0;
        QObject::connect(&edit, &QLineEdit::editingFinished, [&finished]() { ++finished; });
        edit.setText(QStringLiteral("abc"));
        edit.buttonClicked();
        check(finished == 1, "ButtonLineEdit.buttonClicked emits editingFinished");
        search.setText(QStringLiteral("needle"));
        search.updateButton(search.text());
        const qint64 cancelKey = btn.icon().cacheKey();
        search.buttonClicked();
        check(search.text().isEmpty() && cancelKey != 0 && btn.icon().cacheKey() != cancelKey,
              "SearchLineEdit.buttonClicked clears non-empty search and swaps icon");
    }
    {
        const QString dir = QDir::tempPath() + QStringLiteral("/vmp312_f2_selftest");
        QDir().mkpath(dir);
        const QString projectPath = dir + QStringLiteral("/work.vmp");
        const QString savedPath = dir + QStringLiteral("/saved.vmp");
        const QString exePath = dir + QStringLiteral("/input.exe");
        const QString failPath = dir + QStringLiteral("/no_such_dir_xyz/out.vmp");
        QFile::remove(projectPath);
        QFile::remove(savedPath);
        QFile::remove(failPath);
        QByteArray pe(0x400, 0);
        pe[0] = 'M';
        pe[1] = 'Z';
        pe[0x3c] = static_cast<char>(0x80);
        pe[0x80] = 'P';
        pe[0x81] = 'E';
        pe[0x84] = 0x4c;
        pe[0x85] = 0x01;
        pe[0x86] = 1;
        pe[0x94] = static_cast<char>(0xe0);
        pe[0x96] = 0x02;
        pe[0x98] = 0x0b;
        pe[0x99] = 0x01;
        const int opt = 0x98;
        pe[opt + 4] = 0x00;
        pe[opt + 5] = 0x02;
        pe[opt + 16] = 0x00;
        pe[opt + 17] = 0x10;
        pe[opt + 28] = 0x00;
        pe[opt + 29] = 0x00;
        pe[opt + 30] = 0x40;
        pe[opt + 32] = 0x00;
        pe[opt + 33] = 0x10;
        pe[opt + 36] = 0x00;
        pe[opt + 37] = 0x02;
        pe[opt + 40] = 4;
        pe[opt + 48] = 2;
        pe[opt + 56] = 0x00;
        pe[opt + 57] = 0x30;
        pe[opt + 68] = 3;
        pe[opt + 92] = 16;
        const int sec = opt + 0xe0;
        const char *secName = ".text";
        for (int i = 0; i < 6; ++i)
            pe[sec + i] = secName[i];
        pe[sec + 8] = 0x00;
        pe[sec + 9] = 0x02;
        pe[sec + 12] = 0x00;
        pe[sec + 13] = 0x10;
        pe[sec + 16] = 0x00;
        pe[sec + 17] = 0x02;
        pe[sec + 20] = 0x00;
        pe[sec + 21] = 0x02;
        pe[sec + 36] = 0x20;
        pe[sec + 38] = 0x00;
        pe[sec + 39] = 0x60;
        for (int i = 0; i < 0x200; ++i)
            pe[0x200 + i] = static_cast<char>(0x40 + (i % 0x3f));
        QFile exeFile(exePath);
        check(exeFile.open(QIODevice::WriteOnly | QIODevice::Truncate), "selftest writes minimal PE fixture");
        exeFile.write(pe);
        exeFile.close();
        vmpcfg::Project p;
        p.version = "1";
        p.hasVersion = true;
        p.protection.inputFileName = exePath.toLocal8Bit().constData();
        p.protection.options = vmpcfg::cpPack;
        vmpcfg::Procedure proc;
        proc.mapAddress = "0x401000";
        proc.includedInCompilation = true;
        proc.hasIncludedInCompilation = true;
        proc.compilationType = static_cast<int>(vmpcfg::ctMutation);
        proc.hasCompilationType = true;
        p.protection.procedures.push_back(proc);
        p.protection.hasProcedures = true;
        p.script.present = true;
        p.script.includedInCompilation = true;
        p.script.hasIncludedInCompilation = true;
        p.script.hasCdata = true;
        p.script.text = "function main() { return 0; }";
        std::string serError;
        check(vmpcfg::serialize_file(projectPath.toLocal8Bit().constData(), p, serError),
              "selftest serializes project with vmpcfg");
        MainWindow w;
        w.loadFile(projectPath);
        check(w.isProjectLoaded() && w.functionCount() == 1 && w.treeTopLevelCount() >= 7,
              "MainWindow.loadFile parses project and populates tree");
        ScriptEdit *editor = w.findChild<ScriptEdit *>(QStringLiteral("scriptEdit"));
        check(editor != Q_NULLPTR && editor->text() == QStringLiteral("function main() { return 0; }"),
              "MainWindow.loadFile loads project script into editor");
        check(w.addFunctionNamed(QStringLiteral("0x402000"), 0) && w.functionCount() == 2,
              "MainWindow.addFunctionNamed adds procedure to model");
        check(w.addFolderNamed(QStringLiteral("Group")) && w.project().protection.folders.size() == 1,
              "MainWindow.addFolderNamed adds folder to model");
        check(w.addLicenseNamed(QStringLiteral("Alice"), QStringLiteral("a@b.c"))
              && w.project().licenseManager.licenses.size() == 1,
              "MainWindow.addLicenseNamed adds license to model");
        check(w.addWatermarkNamed(QStringLiteral("wm1")) && w.project().watermarks.size() == 1,
              "MainWindow.addWatermarkNamed adds watermark to model");
        w.createKeyPair();
        check(w.project().licenseManager.bits == 2048
              && !w.project().licenseManager.modulus.empty()
              && !w.project().licenseManager.privateExp.empty()
              && w.project().licenseManager.algorithm == "RSA",
              "MainWindow.createKeyPair generates real RSA-2048 key material");
        check(w.selectFirstFunction() && w.currentNodeKind() == MainWindow::NodeFunction
              && w.currentNodeIndex() == 0, "MainWindow.selectFirstFunction selects first function");
        check(w.renameNode(MainWindow::NodeFunction, 1, QStringLiteral("0x402010"))
              && w.project().protection.procedures[1].mapAddress == "0x402010",
              "MainWindow.renameNode renames procedure");
        check(w.setFunctionCompilation(1, 2) && w.project().protection.procedures[1].compilationType == 2,
              "MainWindow.setFunctionCompilation sets mutation/virtualization type");
        check(w.setFunctionIncluded(1, false) && !w.project().protection.procedures[1].includedInCompilation,
              "MainWindow.setFunctionIncluded excludes function");
        check(w.deleteNode(MainWindow::NodeFunction, 1) && w.functionCount() == 1,
              "MainWindow.deleteNode removes procedure");
        editor->setText(QStringLiteral("print(1);"));
        check(w.saveProjectTo(savedPath) && QFileInfo(savedPath).size() > 0,
              "MainWindow.saveProjectTo writes project file");
        const vmpcfg::ParseResult reparsed = vmpcfg::parse_file(savedPath.toLocal8Bit().constData());
        check(reparsed.ok && reparsed.project.protection.procedures.size() == 1
              && reparsed.project.protection.folders.size() == 1
              && reparsed.project.licenseManager.licenses.size() == 1
              && reparsed.project.watermarks.size() == 1
              && reparsed.project.script.text == "print(1);",
              "MainWindow.saveProjectTo round-trips model and script through vmpcfg parser");
        check(!w.saveProjectTo(failPath), "MainWindow.saveProjectTo reports failure for unwritable path");
        check(w.compileProject() && w.lastCompileOk() == 1 && QFileInfo(w.lastCompileOutput()).size() > 0,
              "MainWindow.compileProject runs real peprotect pipeline and writes output");
        check(w.lastCompileReport().contains(QStringLiteral("validate_pe"))
              && w.lastCompileReport().contains(QStringLiteral("mutate_function"))
              && w.lastCompileReport().contains(QStringLiteral("ran"))
              && w.lastCompileReport().contains(QStringLiteral("pack"))
              && w.lastCompileReport().contains(QStringLiteral("transformed=1")),
              "MainWindow.compileProject reports real stage results and transform");
        MainWindow invalid;
        invalid.addFunctionNamed(QStringLiteral("0x401000"), 0);
        check(!invalid.compileProject() && invalid.lastCompileReport().contains(QStringLiteral("Validation:")),
              "MainWindow.compileProject fails validation without input file");
        check(w.closeFile() && !w.isProjectLoaded() && w.treeTopLevelCount() == 0,
              "MainWindow.closeFile clears loaded project and tree");
        QFile::remove(projectPath);
        QFile::remove(savedPath);
        QFile::remove(exePath);
        QFile::remove(w.lastCompileOutput());
        QFile::remove(dir + QStringLiteral("/input.vmp.exe"));
    }
    std::printf("SELFTEST summary pass=%d fail=%d\n", g_pass, g_fail);
    return g_fail;
}
