#include "AboutDialog.h"
AboutDialog::AboutDialog(QWidget * parent)
    : Dialog(parent)
{
}
AboutDialog::~AboutDialog()
{
}
void AboutDialog::purchaseLicense()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/order?products[1][id]=35518")));
}
void AboutDialog::purchaseSubscriptionPersonal()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/order?products[1][id]=35518")));
}
void AboutDialog::purchaseSubscriptionCompany()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/order?products[1][id]=35531")));
}
void AboutDialog::help()
{
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://vmpsoft.com/vmprotect/user-manual")));
}
