#pragma once
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QDate>
#include <QtCore/QPoint>
#include <QtCore/QVector>
#include <QtCore/QModelIndex>
#include <QtCore/QItemSelection>
#include <QtCore/QAbstractItemModel>
#include <QtCore/QUrl>
#include <QtCore/QFile>
#include <QtWidgets/QAbstractButton>
#include <QtGui/QDesktopServices>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QDialog>
#include <QtWidgets/QWidget>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QAbstractScrollArea>
#include <QtWidgets/QTreeView>
#include <QtWidgets/QTableView>
#include <QtWidgets/QStyledItemDelegate>
enum NotificationType : int;
enum CompilationType : int;
class BaseObject
{
public:
    virtual ~BaseObject() {}
};
class ProjectNode
{
public:
    ProjectNode() : m_blocked(false) {}
    virtual ~ProjectNode() {}
    const QString &name() const { return m_name; }
    void setName(const QString &name) { m_name = name; }
    bool blocked() const { return m_blocked; }
    void setBlocked(bool blocked) { m_blocked = blocked; }
private:
    QString m_name;
    bool m_blocked;
};
class Property;
struct SCNotification
{
    struct Header { int code; } nmhdr;
};
