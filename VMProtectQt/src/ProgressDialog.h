#pragma once
#include "qt_common.h"
#include "Dialog.h"
class QProgressBar;
class ProgressDialog : public Dialog
{
    Q_OBJECT
public:
    explicit ProgressDialog(QWidget *parent = Q_NULLPTR);
    virtual ~ProgressDialog();
    void bindWidgets(QProgressBar *bar, QLabel *captionLabel);
signals:
    void cancel();
public slots:
    void startProgress(const QString & caption, qulonglong max);
    void stepProgress(qulonglong value);
    void notify(NotificationType type, BaseObject* sender, const QString & message);
    void cancelClicked();
private:
    QProgressBar *m_progressBar;
    QLabel *m_captionLabel;
};
