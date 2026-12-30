#pragma once
#include "qt_common.h"
class Application : public QApplication
{
    Q_OBJECT
public:
    Application(int &argc, char **argv);
    virtual ~Application();
signals:
    void fileOpenEvent(const QString & arg0);
};
