#include "dataformatter.h"

DataFormatter::DataFormatter(QObject *parent)
    : QObject{parent}
{
}

Q_INVOKABLE QString DataFormatter::formatValue(DisplayDataModes mode, int value) const {
    switch (mode) {
    case DisplayDataModes::DEC:{
        int unsignedVal = value & 0xFF;
        int8_t signedVal = static_cast<int8_t>(value & 0xFF);

        if (unsignedVal == signedVal) {
            return QString::number(unsignedVal);
        } else {
            return QString("%1 (%2)").arg(unsignedVal).arg(signedVal);
        }
        break;
    }
    case DisplayDataModes::BIN:{
        return QString::number(value & 0xFF, 2).rightJustified(8, '0');
        break;
    }
    case DisplayDataModes::HEX:{
        return QString::number(value, 16).toUpper();
        break;
    }
    case DisplayDataModes::ASM:{
        QString result{};
        DecodedInstruction decodedCommand = ISA::decode(value);
        switch (decodedCommand.type) {
        case Opcode::ADD:{
            result = "ADD R"+QString::number(decodedCommand.reg1)+" R"+QString::number(decodedCommand.reg2);
            break;
        }
        case Opcode::SUB:{
            result = "SUB R"+QString::number(decodedCommand.reg1)+" R"+QString::number(decodedCommand.reg2);
            break;
        }
        case Opcode::JMP:{
            result = "JMP [R"+QString::number(decodedCommand.reg1)+"]";
            break;
        }
        case Opcode::JMP_EQ:{
            result = "JMP_EQ [R"+QString::number(decodedCommand.reg1)+"]";
            break;
        }
        case Opcode::JMP_LT:{
            result = "JMP_LT [R"+QString::number(decodedCommand.reg1)+"]";
            break;
        }
        case Opcode::JMP_GT:{
            result = "JMP_GT [R"+QString::number(decodedCommand.reg1)+"]";
            break;
        }
        case Opcode::CMP:{
            result = "CMP R0 R"+QString::number(decodedCommand.reg2);
            break;
        }
        case Opcode::LOAD_PTR:{
            result = "LOAD_PTR [R"+QString::number(decodedCommand.reg2)+"]";
            break;
        }
        case Opcode::STORE_PTR:{
            result = "STORE_PTR [R"+QString::number(decodedCommand.reg2)+"]";
            break;
        }
        case Opcode::LOAD:{
            result = "LOAD R"+QString::number(decodedCommand.reg1)+" ["+QString::number(decodedCommand.address)+"]";
            break;
        }
        case Opcode::STORE:{
            result = "STORE R"+QString::number(decodedCommand.reg1)+" ["+QString::number(decodedCommand.address)+"]";
            break;
        }
        case Opcode::HALT:{
            result = "HALT";
            break;
        }
        case Opcode::UNKNOWN:{
            return "U";
        }
        default:
            break;
        }
        return result;
        break;
    }
    default:
        break;
    }
    return "U";
}
