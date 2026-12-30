#include "theme_win.h"
#include <QtCore/QFile>
#include <QtWidgets/QWidget>
#ifdef Q_OS_WIN
#include <windows.h>
#include <dwmapi.h>
#endif
bool vmpSystemPrefersDark()
{
#ifdef Q_OS_WIN
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0u, KEY_READ, &key) != ERROR_SUCCESS)
        return false;
    DWORD value = 1u;
    DWORD bytes = static_cast<DWORD>(sizeof(value));
    DWORD type = 0u;
    const LONG rc = RegQueryValueExW(key, L"AppsUseLightTheme", nullptr, &type, reinterpret_cast<LPBYTE>(&value), &bytes);
    RegCloseKey(key);
    return rc == ERROR_SUCCESS && type == REG_DWORD && bytes == sizeof(value) && value == 0u;
#else
    return false;
#endif
}
QString vmpThemeStyleSheet(bool dark)
{
    QFile styleFile(dark ? QStringLiteral(":/dark.qss") : QStringLiteral(":/light.qss"));
    if (!styleFile.open(QIODevice::ReadOnly | QIODevice::Text))
        return QString();
    return QString::fromUtf8(styleFile.readAll());
}
bool vmpApplyTitleBarTheme(QWidget * window, bool dark)
{
#ifdef Q_OS_WIN
    if (!window)
        return false;
    const HWND hwnd = reinterpret_cast<HWND>(window->winId());
    if (!hwnd)
        return false;
    const BOOL flag = dark ? TRUE : FALSE;
    HRESULT hr = DwmSetWindowAttribute(hwnd, 20u, &flag, sizeof(flag));
    if (FAILED(hr))
        hr = DwmSetWindowAttribute(hwnd, 19u, &flag, sizeof(flag));
    return SUCCEEDED(hr);
#else
    (void)window;
    (void)dark;
    return false;
#endif
}
