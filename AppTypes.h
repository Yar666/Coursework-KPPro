#ifndef APPTYPES_H
#define APPTYPES_H
#include <QObject>
namespace AppTypes {
    Q_NAMESPACE

    enum DisplayDataModes {
        BIN,
        HEX,
        DEC,
        ASM,
        NoChange,
    };
    Q_ENUM_NS(DisplayDataModes)
}

#endif // APPTYPES_H
