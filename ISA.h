#ifndef ISA_H
#define ISA_H
enum class Opcode {
    ADD,
    SUB,
    JMP,
    JMP_EQ,
    JMP_LT,
    JMP_GT,
    CMP,
    LOAD_PTR,
    STORE_PTR,
    LOAD,
    STORE,
    HALT,
    UNKNOWN,
};
struct DecodedInstruction {
    Opcode type = Opcode::UNKNOWN;
    int reg1 = 0;
    int reg2 = 0;
    int address = 0;
};
class ISA {
public:
    static DecodedInstruction decode(int value);
};

#endif // ISA_H
