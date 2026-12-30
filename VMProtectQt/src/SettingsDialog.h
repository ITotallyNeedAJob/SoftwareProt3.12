#pragma once
#include "qt_common.h"
#include "Dialog.h"
class QCheckBox;
class SettingsDialog : public Dialog
{
    Q_OBJECT
public:
    explicit SettingsDialog(QWidget *parent = Q_NULLPTR);
    virtual ~SettingsDialog();
    void bindWidgets(QComboBox *themeCombo, QComboBox *languageCombo, QCheckBox *optionCheck);
public slots:
    void okButtonClicked();
    void helpClicked();
    void themeChanged(int value);
private:
    QComboBox *m_themeCombo;
    QComboBox *m_languageCombo;
    QCheckBox *m_optionCheck;
    bool m_dark;
};
