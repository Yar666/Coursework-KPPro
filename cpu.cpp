#include "cpu.h"

CPU::CPU(QObject *parent)
    : QObject{parent}
{
    connect(this, &CPU::isBusyChanged, this, &CPU::onIsBusyChanged);
}
Q_INVOKABLE void CPU::runMicrostep(){
    if(m_changeNodesStateToFinishMicrostep != 0){
        return;
    }
    switch (m_stage) {
    case CpuStage::Fetch:{
        handleFetch();
        break;
    }
    case CpuStage::Decode:{
        handleDecode();
        break;
    }
    case CpuStage::Execute:{
        handleExecute();
        break;
    }
    default:{
        break;
    }
    }
    emit isBusyChanged();
};
Q_INVOKABLE void CPU::setWriteTrigger(int nodeId, const QString &targetRegister){
    if(m_nodeModel && m_nodeModel->isNodeExist(nodeId)){
        m_writeTriggers.insert(nodeId, targetRegister);
    } else {
        qWarning() << "Undefined node id [" << nodeId <<"]";
    }


};
void CPU::setRamModel(RamModel* model){
    m_ram = model;
    // m_ram->setInstructionPointer(m_ar);
};
void CPU::setNodeModel(NodeModel* model){
    m_nodeModel = model;
};
Q_INVOKABLE void CPU::reset() {
    if (m_isAutoRun) {
        m_isAutoRun = false;
        emit isAutoRunChanged();
    }
    m_changeNodesStateToFinishMicrostep = 0;
    for(int i=0; i<4; i++) {
        m_registers[i] = 0;
    }
    emit reg0Changed();
    emit reg1Changed();
    emit reg2Changed();
    emit reg3Changed();
    m_pc = 0;
    emit pcChanged();
    m_ir = 0;
    emit irChanged();
    emit irViewChanged();
    m_ar = 0;
    emit arChanged();
    m_flags[0] = 0; emit regOChanged();
    m_flags[1] = 0; emit regZChanged();
    m_flags[2] = 0; emit regNChanged();


    m_stage = CpuStage::Fetch;
    emit stageChanged();

    m_microStepCounter = 0;
    m_virtualData = 0;

    m_jumpTaken = false;
    m_targetJumpAddress = 0;

    setControlPaths(ControlPath::NoPath);
    m_currentInstructionAddress = 0;
    emit currentInstructionAddressChanged();
    setDescription("CPU Reset");
    emit isBusyChanged();
}
void CPU::handleFetch(){
    switch (m_microStepCounter) {
    case 0: {
        setDescription("Sending PC address to address register");
        emit irViewChanged();
        m_changeNodesStateToFinishMicrostep = setControlPaths(PC_To_AR);
        m_virtualData = m_pc;
        break;
    }
    case 1:{
        setDescription("Sending the address and control signal to RAM");
        m_changeNodesStateToFinishMicrostep = setControlPaths(
            Ram_ReadEnable | AddressBus
        );
        break;
    }
    case 2:{
        m_currentInstructionAddress = m_pc;
        emit currentInstructionAddressChanged();
        m_pc++;
        emit pcChanged();
        m_irView = DisplayDataModes::BIN;
        setDescription("Writing data to the instruction register");
        m_virtualData = m_ram->getData(m_ar);
        m_changeNodesStateToFinishMicrostep = setControlPaths(
            Databus_To_IR | Ram_ReadEnable | AddressBus
        );
        break;
    }
    case 3:{
        setDescription("Ready to Decode");
        m_changeNodesStateToFinishMicrostep = setControlPaths(NoPath);
        m_stage = CpuStage::Decode;
        emit stageChanged();
        m_microStepCounter = -1;
        break;
    }
    default:{
        break;
    }
    }
    m_microStepCounter++;
};
void CPU::handleDecode(){
    switch (m_microStepCounter) {
    case 0: {
        setDescription("Command decoding");
        decodedCommand = ISA::decode(m_ir);
        m_irView = DisplayDataModes::ASM;
        emit irViewChanged();
        break;
    }
    case 1: {
        if(decodedCommand.type == Opcode::LOAD ||
           decodedCommand.type == Opcode::STORE){
            setDescription("Moving pointer address to Address Register");
            m_ar = decodedCommand.address;
            emit arChanged();
        } else {
            setDescription("Ready to Execute");
            m_stage = CpuStage::Execute;
            emit stageChanged();
            m_microStepCounter = -1;
        }
        break;
    }
    case 2:{
        setDescription("Ready to Execute");
        m_stage = CpuStage::Execute;
        emit stageChanged();
        m_microStepCounter = -1;
        break;
    }
    default:{
        break;
    }
    }
    m_microStepCounter++;
};
void CPU::handleExecute(){
    //todo обработать все команды
    switch (decodedCommand.type) {
    case Opcode::ADD:
    case Opcode::SUB:
    case Opcode::CMP:{
        executeALU();
        break;
    }
    case Opcode::JMP:
    case Opcode::JMP_EQ:
    case Opcode::JMP_LT:
    case Opcode::JMP_GT:{
        executeJump();
        break;
    }
    case Opcode::LOAD_PTR:
    case Opcode::STORE_PTR:{
        executeIndirectMemory();
        break;
    }
    case Opcode::LOAD:
    case Opcode::STORE:{
        executeMemory();
        break;
    }
    case Opcode::HALT:{
        setDescription("HALTED!");
        break;
    }
    case Opcode::UNKNOWN:{
        break;
    }
    default:
        break;
    }
};
void CPU::executeALU(){
    static const ControlPath regInputs[] = {
        ControlPath::Reg0_From_ControlUnit,
        ControlPath::Reg1_From_ControlUnit,
        ControlPath::Reg2_From_ControlUnit,
        ControlPath::Reg3_From_ControlUnit
    };
    static const ControlPath regOutputs[] = {
        ControlPath::Reg0_To_ControlUnit,
        ControlPath::Reg1_To_ControlUnit,
        ControlPath::Reg2_To_ControlUnit,
        ControlPath::Reg3_To_ControlUnit
    };
    static int result{};
    char r1 = decodedCommand.reg1;
    char r2 = decodedCommand.reg2;
    switch (m_microStepCounter) {
    case 0:{
        setDescription("Sending operands to CU");
        m_changeNodesStateToFinishMicrostep = setControlPaths(regOutputs[r1] | regOutputs[r2]);
        break;
    }
    case 1:{
        setDescription("Sending operands to ALU");
        m_changeNodesStateToFinishMicrostep = setControlPaths(ControlUnit_To_ALU);
        break;
    }
    case 2: {
        setDescription("Calculating and updating flags");
        m_changeNodesStateToFinishMicrostep = setControlPaths(ALU_To_ControlUnit);
        int val1 = (int8_t)m_registers[r1];
        int val2 = (int8_t)m_registers[r2];
        if(decodedCommand.type == Opcode::ADD){
            result = val1+val2;
        } else if(decodedCommand.type == Opcode::SUB || decodedCommand.type == Opcode::CMP) {
            result = val1-val2;
        }
        bool overflow = result > 127 || result < -128;
        result = (int8_t)result;
        m_flags[0] = overflow ? 1 : 0;
        emit regOChanged();
        m_flags[1] = (result == 0) ? 1 : 0;
        emit regZChanged();
        m_flags[2] = (result < 0) ? 1 : 0;
        emit regNChanged();
        break;
    } case 3:{
        setDescription("Saving results");
        if (decodedCommand.type != Opcode::CMP) {
            m_virtualData = result;
            m_changeNodesStateToFinishMicrostep = setControlPaths(regInputs[r1]);
        }
        break;
    }
    case 4: {
        m_changeNodesStateToFinishMicrostep = setControlPaths(NoPath);
        setDescription("Instruction completed");
        m_stage = CpuStage::Fetch;
        emit stageChanged();
        m_microStepCounter = -1;
        break;
    }
    default:{
        break;
    }
    }
    m_microStepCounter++;
};
void CPU::executeJump() {
    switch (m_microStepCounter) {
    case 0:{
        setDescription("Checking the transition conditions");
        m_jumpTaken = false;
        m_targetJumpAddress = m_registers[decodedCommand.reg1];
        switch (decodedCommand.type) {
        case Opcode::JMP:
            m_jumpTaken = true;
            break;
        case Opcode::JMP_EQ:
            m_jumpTaken = m_flags[1]; // zero
            break;
        case Opcode::JMP_GT:
            m_jumpTaken = !m_flags[1] && m_flags[0]==m_flags[2]; // !zero and ovf == neg
            break;
        case Opcode::JMP_LT:
            m_jumpTaken = m_flags[0]!=m_flags[2]; // ovf != neg
            break;
        default:
            m_jumpTaken = false;
            break;
        }
        break;
    }
    case 1:{
        static const ControlPath regOutputs[] = {
            ControlPath::Reg0_To_ControlUnit,
            ControlPath::Reg1_To_ControlUnit,
            ControlPath::Reg2_To_ControlUnit,
            ControlPath::Reg3_To_ControlUnit
        };
        if (m_jumpTaken) {
            setDescription(QString("Copy from R%1 to program counter and jump taken to address [0x%2]")
                               .arg(decodedCommand.reg1)
                               .arg(QString::number(m_targetJumpAddress, 16).toUpper()));
            m_changeNodesStateToFinishMicrostep = setControlPaths(regOutputs[decodedCommand.reg1]);
            m_pc = m_targetJumpAddress;
            emit pcChanged();
        } else {
            setDescription("Jump condition not met. Continuing.");
        }
        break;
    }
    case 2: {
        m_changeNodesStateToFinishMicrostep = setControlPaths(ControlPath::NoPath);
        setDescription("Instruction completed");
        m_stage = CpuStage::Fetch;
        emit stageChanged();
        m_microStepCounter = -1;
        break;
    }
    default:{
        break;
    }
    }
    m_microStepCounter++;
}
void CPU::executeMemory(){
    static const ControlPath regInputs[] = {
        ControlPath::Reg0_From_Databus,
        ControlPath::Reg1_From_Databus,
        ControlPath::Reg2_From_Databus,
        ControlPath::Reg3_From_Databus
    };
    static const ControlPath regOutputs[] = {
        ControlPath::Reg0_To_Databus,
        ControlPath::Reg1_To_Databus,
        ControlPath::Reg2_To_Databus,
        ControlPath::Reg3_To_Databus
    };
    bool isStore = (decodedCommand.type == Opcode::STORE || decodedCommand.type == Opcode::STORE_PTR);
    int regIndex = decodedCommand.reg1;
    switch (m_microStepCounter) {
    case 0:{
        setDescription("Sending the address and control signal to RAM");
        if(isStore){
            m_changeNodesStateToFinishMicrostep = setControlPaths(
                Ram_WriteEnable | AddressBus
            );
        } else {
            m_changeNodesStateToFinishMicrostep = setControlPaths(
                Ram_ReadEnable | AddressBus
            );
        }

        break;
    }
    case 1: {
        if(isStore){
            setDescription("Writing data to the RAM");
            m_virtualData = m_registers[regIndex];
            m_changeNodesStateToFinishMicrostep = setControlPaths(
                regOutputs[regIndex] | Ram_WriteEnable | AddressBus
            );
        } else {
            setDescription("Writing data to the R"+QString::number(regIndex));
            m_virtualData = m_ram->getData(m_ar);
            m_changeNodesStateToFinishMicrostep = setControlPaths(
                regInputs[regIndex] | Ram_ReadEnable | AddressBus
            );
        }

        break;
    }case 2: {
        m_changeNodesStateToFinishMicrostep = setControlPaths(ControlPath::NoPath);
        setDescription("Instruction completed");
        m_stage = CpuStage::Fetch;
        emit stageChanged();
        m_microStepCounter = -1;
        break;
    }
    default:{
        break;
    }
    }
    m_microStepCounter++;
};
void CPU::executeIndirectMemory(){
    static const ControlPath regInputs[] = {
        ControlPath::Reg0_From_Databus,
        ControlPath::Reg1_From_Databus,
        ControlPath::Reg2_From_Databus,
        ControlPath::Reg3_From_Databus
    };
    static const ControlPath regOutputs[] = {
        ControlPath::Reg0_To_Databus,
        ControlPath::Reg1_To_Databus,
        ControlPath::Reg2_To_Databus,
        ControlPath::Reg3_To_Databus
    };
    static const ControlPath regToCU[] = {
        ControlPath::Reg0_To_ControlUnit,
        ControlPath::Reg1_To_ControlUnit,
        ControlPath::Reg2_To_ControlUnit,
        ControlPath::Reg3_To_ControlUnit
    };
    bool isStore = (decodedCommand.type == Opcode::STORE || decodedCommand.type == Opcode::STORE_PTR);
    int destReg = decodedCommand.reg1;
    int sourceReg = decodedCommand.reg2;
    switch (m_microStepCounter) {
    case 0:
        setDescription("Write data to the address register");
        m_virtualData = m_registers[sourceReg];
        m_changeNodesStateToFinishMicrostep = setControlPaths(regToCU[sourceReg]);
        break;
    case 1:
        setDescription("Sending the address and control signal to RAM");
        if(isStore){
            m_changeNodesStateToFinishMicrostep = setControlPaths(
                Ram_WriteEnable | AddressBus
            );
        } else {
            m_changeNodesStateToFinishMicrostep = setControlPaths(
                Ram_ReadEnable | AddressBus
            );
        }
        break;
    case 2:

        if(isStore){
            setDescription("Reading RAM to R" + QString::number(destReg));
            m_virtualData = m_registers[destReg];
            m_changeNodesStateToFinishMicrostep = setControlPaths(
                regOutputs[destReg] | Ram_WriteEnable | AddressBus
            );
        } else {
            setDescription("Writing data to the R0");
            m_virtualData = m_ram->getData(m_ar);
            m_changeNodesStateToFinishMicrostep = setControlPaths(
                regInputs[destReg] | Ram_ReadEnable | AddressBus
            );
        }
        break;
    case 3:
        m_changeNodesStateToFinishMicrostep = setControlPaths(ControlPath::NoPath);
        setDescription("Instruction completed");
        m_stage = CpuStage::Fetch;
        emit stageChanged();
        m_microStepCounter = -1;
        break;
    default:
        break;
    }
    m_microStepCounter++;
}
void CPU::onNodeStatusChanged(int nodeId, bool active){
    if(m_writeTriggers.contains(nodeId)){
        QString target = m_writeTriggers[nodeId];
        if(active){
            if (target == "Register0") {
                if (currentControlPathState.testFlag(ControlPath::Reg0_From_Databus) ||
                    currentControlPathState.testFlag(ControlPath::Reg0_From_ControlUnit))
                {
                    m_registers[0] = m_virtualData;
                    emit reg0Changed();
                }
            } else if (target == "Register1") {
                if (currentControlPathState.testFlag(ControlPath::Reg1_From_Databus) ||
                    currentControlPathState.testFlag(ControlPath::Reg1_From_ControlUnit))
                {
                    m_registers[1] = m_virtualData;
                    emit reg1Changed();
                }
            } else if (target == "Register2") {
                if (currentControlPathState.testFlag(ControlPath::Reg2_From_Databus) ||
                    currentControlPathState.testFlag(ControlPath::Reg2_From_ControlUnit))
                {
                    m_registers[2] = m_virtualData;
                    emit reg2Changed();
                }
            } else if (target == "Register3") {
                if (currentControlPathState.testFlag(ControlPath::Reg3_From_Databus) ||
                    currentControlPathState.testFlag(ControlPath::Reg3_From_ControlUnit))
                {
                    m_registers[3] = m_virtualData;
                    emit reg3Changed();
                }
            } else if (target == "IR") {
                if (currentControlPathState.testFlag(ControlPath::Databus_To_IR)) {
                    m_ir = m_virtualData;
                    emit irChanged();
                }
            } else if (target == "AddressRegister"){
                m_ar = m_virtualData;
                emit arChanged();
            } else if (target == "RAM"){
                m_ram->setDataInCell(m_ar, m_virtualData);
            }else if (target == "CU"){
                if(decodedCommand.type == Opcode::LOAD_PTR ||decodedCommand.type == Opcode::STORE_PTR){
                    m_ar = m_virtualData;
                    emit arChanged();
                }
            }
        }

        m_changeNodesStateToFinishMicrostep--;
        if (m_changeNodesStateToFinishMicrostep == 0) {
            emit isBusyChanged();
        }

    }

};
int CPU::setControlPaths(ControlPaths newPaths){
    int wiresNeedActivateCount{};
    ControlPaths changedPaths = currentControlPathState ^ newPaths;
    if(changedPaths == ControlPath::NoPath){
        return 0;
    }
    static const QVector<ControlPath> allFlags {
        ControlPath::Ram_ReadEnable,
        ControlPath::Ram_WriteEnable,
        ControlPath::AddressBus,
        ControlPath::PC_To_AR,
        ControlPath::Databus_To_IR,

        ControlPath::Reg0_From_Databus,
        ControlPath::Reg0_To_Databus,
        ControlPath::Reg1_From_Databus,
        ControlPath::Reg1_To_Databus,
        ControlPath::Reg2_From_Databus,
        ControlPath::Reg2_To_Databus,
        ControlPath::Reg3_From_Databus,
        ControlPath::Reg3_To_Databus,

        ControlPath::Reg0_From_ControlUnit,
        ControlPath::Reg0_To_ControlUnit,
        ControlPath::Reg1_From_ControlUnit,
        ControlPath::Reg1_To_ControlUnit,
        ControlPath::Reg2_From_ControlUnit,
        ControlPath::Reg2_To_ControlUnit,
        ControlPath::Reg3_From_ControlUnit,
        ControlPath::Reg3_To_ControlUnit,

        ControlPath::ControlUnit_To_ALU,
        ControlPath::ALU_To_ControlUnit,
    };
    for(ControlPath path: allFlags){
        if(changedPaths.testFlag(path)){
            bool isActive = newPaths.testFlag(path);
            applySignal(path, isActive);
            if (path == ControlPath::ControlUnit_To_ALU) {
                wiresNeedActivateCount += 2;
            }
            else {
                wiresNeedActivateCount++;
            }
        }
    }
    currentControlPathState = newPaths;
    return wiresNeedActivateCount;
}
void CPU::applySignal(ControlPath path, bool isActive){
    switch(path){
    case ControlPath::Ram_ReadEnable:{
        emit controlSignalRAMChanged("ReadEnable", isActive);
        break;
    }
    case ControlPath::Ram_WriteEnable:{
        emit controlSignalRAMChanged("WriteEnable", isActive);
        break;
    }
    case ControlPath::AddressBus:{
        emit controlSignalRAMChanged("AddressBus", isActive);
        break;
    }
    case ControlPath::PC_To_AR:{
        emit activateDataBusPath("PC_to_AR", isActive);
        break;
    }
    case ControlPath::Databus_To_IR:{
        emit activateDataBusPath("IR", isActive);
        break;
    }
    case ControlPath::Reg0_From_Databus: {
        emit activateDataBusPath("Reg0_From_Databus", isActive);
        break;
    }
    case ControlPath::Reg0_To_Databus: {
        emit activateDataBusPath("Reg0_To_Databus", isActive);
        break;
    }
    case ControlPath::Reg1_From_Databus: {
        emit activateDataBusPath("Reg1_From_Databus", isActive);
        break;
    }
    case ControlPath::Reg1_To_Databus: {
        emit activateDataBusPath("Reg1_To_Databus", isActive);
        break;
    }
    case ControlPath::Reg2_From_Databus: {
        emit activateDataBusPath("Reg2_From_Databus", isActive);
        break;
    }
    case ControlPath::Reg2_To_Databus: {
        emit activateDataBusPath("Reg2_To_Databus", isActive);
        break;
    }
    case ControlPath::Reg3_From_Databus: {
        emit activateDataBusPath("Reg3_From_Databus", isActive);
        break;
    }
    case ControlPath::Reg3_To_Databus: {
        emit activateDataBusPath("Reg3_To_Databus", isActive);
        break;
    }

    case ControlPath::Reg0_From_ControlUnit: {
        emit activateDataBusPath("Reg0_From_ControlUnit", isActive);
        break;
    }
    case ControlPath::Reg0_To_ControlUnit: {
        emit activateDataBusPath("Reg0_To_ControlUnit", isActive);
        break;
    }
    case ControlPath::Reg1_From_ControlUnit: {
        emit activateDataBusPath("Reg1_From_ControlUnit", isActive);
        break;
    }
    case ControlPath::Reg1_To_ControlUnit: {
        emit activateDataBusPath("Reg1_To_ControlUnit", isActive);
        break;
    }
    case ControlPath::Reg2_From_ControlUnit: {
        emit activateDataBusPath("Reg2_From_ControlUnit", isActive);
        break;
    }
    case ControlPath::Reg2_To_ControlUnit: {
        emit activateDataBusPath("Reg2_To_ControlUnit", isActive);
        break;
    }
    case ControlPath::Reg3_From_ControlUnit: {
        emit activateDataBusPath("Reg3_From_ControlUnit", isActive);
        break;
    }
    case ControlPath::Reg3_To_ControlUnit: {
        emit activateDataBusPath("Reg3_To_ControlUnit", isActive);
        break;
    }

    case ControlPath::ControlUnit_To_ALU: {
        emit activateDataBusPath("ControlUnit_To_ALU", isActive);
        break;
    }
    case ControlPath::ALU_To_ControlUnit: {
        emit activateDataBusPath("ALU_To_ControlUnit", isActive);
        break;
    }
    default:
        qFatal() << "This path is not implemented";
        break;
    }

}
void CPU::setDescription(const QString &desc) {
    if (m_currentDescription == desc) return;
    m_currentDescription = desc;
    emit microStepChanged();
}
void CPU::onIsBusyChanged() {
    if (!isBusy() && m_isAutoRun) {
        QTimer::singleShot(m_clockDelay, this, &CPU::runMicrostep);
    }
}
void CPU::setAutoRun(bool active) {
    if (m_isAutoRun == active) return;
    m_isAutoRun = active;
    emit isAutoRunChanged();

    if (m_isAutoRun && !isBusy()) {
        runMicrostep();
    }
}
