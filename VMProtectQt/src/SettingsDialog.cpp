#include "SettingsDialog.h"
#include "vmp_core_targets.h"
#include "theme_win.h"
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QApplication>
#include <QtCore/QCoreApplication>
SettingsDialog::SettingsDialog(QWidget * parent)
    : Dialog(parent)
    , m_themeCombo(Q_NULLPTR)
    , m_languageCombo(Q_NULLPTR)
    , m_optionCheck(Q_NULLPTR)
    , m_dark(false)
{
}
SettingsDialog::~SettingsDialog()
{
}
void SettingsDialog::bindWidgets(QComboBox *themeCombo, QComboBox *languageCombo, QCheckBox *optionCheck)
{
    m_themeCombo = themeCombo;
    m_languageCombo = languageCombo;
    m_optionCheck = optionCheck;
}
void SettingsDialog::okButtonClicked()
{
    VmpSettings &settings = VmpSettings::instance();
    if (m_themeCombo)
        settings.setTheme(m_themeCombo->currentIndex());
    if (m_languageCombo) {
        const int langIndex = m_languageCombo->currentIndex();
        const QStringList &langs = settings.languages();
        if (langIndex >= 0 && langIndex < langs.size())
            settings.setLanguage(langs.at(langIndex));
    }
    if (m_optionCheck)
        settings.setOption(m_optionCheck->isChecked());
    accept();
}
void SettingsDialog::helpClicked()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
void SettingsDialog::themeChanged(int value)
{
    if (value == 0)
        value = vmpSystemPrefersDark() ? 2 : 1;
    const bool dark = (value == 2);
    const QString sheet = vmpThemeStyleSheet(dark);
    if (sheet.isEmpty())
        return;
    setStyleSheet(sheet);
    if (QApplication * app = qobject_cast<QApplication *>(QCoreApplication::instance()))
        app->setStyleSheet(sheet);
    vmpApplyTitleBarTheme(window(), dark);
    m_dark = dark;
}
