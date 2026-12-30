#pragma once
#include "qt_common.h"
#include "Dialog.h"
class AboutDialog : public Dialog
{
    Q_OBJECT
public:
    explicit AboutDialog(QWidget *parent = Q_NULLPTR);
    virtual ~AboutDialog();
public slots:
    void purchaseLicense();
    void purchaseSubscriptionPersonal();
    void purchaseSubscriptionCompany();
    void help();
};
