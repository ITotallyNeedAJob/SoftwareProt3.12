#include "GUILog.h"
GUILog::GUILog(QObject * parent)
    : QObject(parent)
    , m_cancelled(false)
{
}
GUILog::~GUILog()
{
}
void GUILog::cancel()
{
    m_cancelled = true;
}
