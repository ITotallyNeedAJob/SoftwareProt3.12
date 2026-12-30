#pragma once
#include "qt_common.h"
class GUILog : public QObject
{
    Q_OBJECT
public:
    explicit GUILog(QObject *parent = Q_NULLPTR);
    virtual ~GUILog();
    bool isCancelled() const { return m_cancelled; }
signals:
    void notify(NotificationType type, BaseObject* sender, const QString & message);
    void startProgress(const QString & arg0, qulonglong arg1);
    void stepProgress(qulonglong arg0);
    void endStage();
public slots:
    void cancel();
private:
    bool m_cancelled;
};
