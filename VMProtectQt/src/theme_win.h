#pragma once
#include <QtCore/QString>
#include <QtCore/qglobal.h>
class QWidget;
bool vmpSystemPrefersDark();
QString vmpThemeStyleSheet(bool dark);
bool vmpApplyTitleBarTheme(QWidget * window, bool dark);
