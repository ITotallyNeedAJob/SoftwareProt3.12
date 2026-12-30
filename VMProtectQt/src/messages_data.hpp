#pragma once
#include <QtCore/QString>
struct MessageEntry {
    int index;
    const char *key;
    const char *value;
};
namespace MessageTable {
int count();
const MessageEntry *entries();
QString value(const QString &key);
}
