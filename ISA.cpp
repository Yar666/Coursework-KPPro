#include "ISA.h"
DecodedInstruction ISA::decode(int value){
    DecodedInstruction result{};
    if((value & 0xC0) == 0x80){
        result.type = Opcode::LOAD;
        result.reg1 = (value & 0x30)>>4;
        result.address = value & 0x0F;
    } else if ((value & 0xC0)==0x40){
        result.type = Opcode::STORE;
        result.reg1 = (value & 0x30)>>4;
        result.address = value & 0x0F;
    } else {
        switch((value & 0xF0)>>4){
        case 0b0000:{
            result.type = Opcode::ADD;
            result.reg1 = (value & 0x0C)>>2;
            result.reg2 = value & 0x03;
            break;
        }
        case 0b0001:{
            result.type = Opcode::SUB;
            result.reg1 = (value & 0x0C)>>2;
            result.reg2 = value & 0x03;
            break;
        }
        case 0b0010:{
            result.type = Opcode::JMP;
            result.reg1 = value & 0x03;
            break;
        }
        case 0b0011:{
            result.type = Opcode::JMP_EQ;
            result.reg1 = value & 0x03;
            break;
        }
        case 0b1100:{
            result.type = Opcode::JMP_LT;
            result.reg1 = value & 0x03;
            break;
        }
        case 0b1101:{
            result.type = Opcode::JMP_GT;
            result.reg1 = value & 0x03;
            break;
        }
        case 0b1110:{
            result.reg1 = 0;
            result.reg2 = value & 0x03;
            switch((value & 0x0C)>>2){
            case 0b00:{
                result.type = Opcode::CMP;
                break;
            }
            case 0b10:{
                result.type = Opcode::LOAD_PTR;
                break;
            }
            case 0b11:{
                result.type = Opcode::STORE_PTR;
                break;
            }
            }

            break;
        }
        case 0b1111:{
            result.type = Opcode::HALT;
            break;
        }
        default:{
            break;
        }
        }
    }
    return result;
}
