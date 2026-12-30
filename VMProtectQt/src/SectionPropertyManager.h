#pragma once
#include "qt_common.h"
#include "PropertyManager.h"
class SectionPropertyManager : public PropertyManager
{
    Q_OBJECT
public:
    explicit SectionPropertyManager(QObject *parent = Q_NULLPTR);
    virtual ~SectionPropertyManager();
};
