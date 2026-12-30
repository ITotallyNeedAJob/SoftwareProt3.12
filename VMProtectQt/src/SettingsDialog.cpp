#include "SettingsDialog.h"
#include "vmp_core_targets.h"
#include <QtWidgets/QCheckBox>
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
        value = VmpSettings::instance().systemDark() ? 2 : 1;
    const QString resource = (value == 2) ? QStringLiteral(":/dark.qss") : QStringLiteral(":/light.qss");
    QFile styleFile(resource);
    if (!styleFile.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    m_dark = (value == 2);
}
