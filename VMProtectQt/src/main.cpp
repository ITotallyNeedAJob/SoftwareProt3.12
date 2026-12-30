#include <QApplication>
#include <QTimer>
#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QPixmap>
#include <QByteArray>
#include <QString>
#include <cstdio>
#include "MainWindow.h"
#include "theme_win.h"
#include "vmp_core_targets.h"
#include "messages_data.hpp"
#include "selftest.h"
int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("VMProtect Ultimate"));
    app.setApplicationVersion(QStringLiteral("3.12.0"));
    app.setOrganizationName(QStringLiteral("VMProtect Software"));
    const bool dark = vmpSystemPrefersDark();
    VmpSettings::instance().setSystemDark(dark);
    app.setStyleSheet(vmpThemeStyleSheet(dark));
    MainWindow window;
    window.show();
    vmpApplyTitleBarTheme(&window, dark);
    const QByteArray openProject = qgetenv("V312_F2_OPEN");
    if (!openProject.isEmpty())
        window.loadFile(QString::fromLocal8Bit(openProject.constData()));
    const bool compileOnStart = qgetenv("V312_F2_COMPILE") == "1";
    if (compileOnStart)
        window.compileProject();
    QTextStream out(stdout);
    out << "qt_version=" << QString::fromLatin1(qVersion()) << "\n";
    out << "messages_loaded=" << window.loadedMessageCount() << "\n";
    out << "messages_table_count=" << MessageTable::count() << "\n";
    out << "message_lookup_Yes=" << MessageTable::value(QStringLiteral("Yes")) << "\n";
    out << "qrc_images=" << window.imageResourceCount() << "\n";
    out << "qrc_dark_qss=" << (QFile::exists(QStringLiteral(":/dark.qss")) ? 1 : 0) << "\n";
    out << "qrc_light_qss=" << (QFile::exists(QStringLiteral(":/light.qss")) ? 1 : 0) << "\n";
    out << "qrc_logo_png=" << (QFile::exists(QStringLiteral(":/images/logo.png")) ? 1 : 0) << "\n";
    out << "theme_dark=" << (dark ? 1 : 0) << "\n";
    out << "window_title=" << window.windowTitle() << "\n";
    out << "window_visible=" << (window.isVisible() ? 1 : 0) << "\n";
    out << "window_size=" << window.width() << "x" << window.height() << "\n";
    out << "project_loaded=" << (window.isProjectLoaded() ? 1 : 0) << "\n";
    out << "project_functions=" << window.functionCount() << "\n";
    out << "compile_ok=" << window.lastCompileOk() << "\n";
    out.flush();
    if (qgetenv("V312_G04_SELFTEST") == "1") {
        const int fails = runV312G04SelfTest();
        out << "selftest_failures=" << fails << "\n";
        out.flush();
        if (fails != 0)
            return 2;
        if (qgetenv("V312_G04_SELFTEST_ONLY") == "1")
            return 0;
    }
    const QByteArray shotPath = qgetenv("V312_G03_SHOT");
    if (!shotPath.isEmpty()) {
        QTimer::singleShot(400, &window, [&window, shotPath]() {
            window.grab().save(QString::fromLocal8Bit(shotPath.constData()));
        });
    }
    const QByteArray autoMs = qgetenv("V312_G03_AUTOCLOSE_MS");
    if (!autoMs.isEmpty()) {
        QTimer::singleShot(autoMs.toInt(), &app, SLOT(quit()));
    }
    return app.exec();
}
