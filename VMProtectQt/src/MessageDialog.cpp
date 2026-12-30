#include "MessageDialog.h"
#include <QtWidgets/QDialogButtonBox>
MessageDialog::MessageDialog(QWidget * parent)
    : Dialog(parent)
    , m_buttonBox(Q_NULLPTR)
    , m_button(Q_NULLPTR)
{
}
MessageDialog::~MessageDialog()
{
}
void MessageDialog::bindWidgets(QDialogButtonBox *buttonBox)
{
    m_buttonBox = buttonBox;
}
void MessageDialog::buttonClicked(QAbstractButton* button)
{
    m_button = button;
    int id = m_buttonBox ? m_buttonBox->standardButton(button) : 0;
    if (id == 0)
        id = -1;
    done(id);
}
