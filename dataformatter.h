#ifndef DATAFORMATTER_H
#define DATAFORMATTER_H

#include <QObject>
#include <QDebug>
#include "ISA.h"
#include "AppTypes.h"
using namespace AppTypes;
class DataFormatter : public QObject
{
    Q_OBJECT
public:
    explicit DataFormatter(QObject *parent = nullptr);

    Q_INVOKABLE QString formatValue(DisplayDataModes mode, int value) const;
};

#endif // DATAFORMATTER_H
