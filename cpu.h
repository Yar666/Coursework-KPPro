#ifndef CPU_H
#define CPU_H

#include <QObject>
#include <QDebug>
#include "rammodel.h"
#include "nodemodel.h"
#include "ISA.h"
#include "AppTypes.h"
#include <QTimer>
using namespace AppTypes;
class CPU : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int reg0 READ reg0 NOTIFY reg0Changed)
    Q_PROPERTY(int reg1 READ reg1 NOTIFY reg1Changed)
    Q_PROPERTY(int reg2 READ reg2 NOTIFY reg2Changed)
    Q_PROPERTY(int reg3 READ reg3 NOTIFY reg3Changed)
    Q_PROPERTY(int regO READ regO NOTIFY regOChanged)
    Q_PROPERTY(int regZ READ regZ NOTIFY regZChanged)
    Q_PROPERTY(int regN READ regN NOTIFY regNChanged)
    Q_PROPERTY(int pc READ pc NOTIFY pcChanged)
    Q_PROPERTY(int ir READ ir NOTIFY irChanged)
    Q_PROPERTY(int ar READ ar NOTIFY arChanged)
    Q_PROPERTY(DisplayDataModes irView READ irView NOTIFY irViewChanged)
    Q_PROPERTY(QString currentMicroStepDescription READ currentMicroStepDescription NOTIFY microStepChanged)
    Q_PROPERTY(CpuStage stage READ stage NOTIFY stageChanged)
    Q_PROPERTY(int currentInstructionAddress READ currentInstructionAddress NOTIFY currentInstructionAddressChanged)
    Q_PROPERTY(bool isAutoRun READ isAutoRun WRITE setAutoRun NOTIFY isAutoRunChanged FINAL)
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY isBusyChanged)
public:
    enum ControlPath {
        NoPath            = 0x00,
        Ram_ReadEnable    = 1 << 0,
        Ram_WriteEnable   = 1 << 1,
        AddressBus        = 1 << 2,
        PC_To_AR          = 1 << 3,
        Databus_To_IR     = 1 << 4,

        Reg0_From_Databus = 1 << 5,
        Reg0_To_Databus   = 1 << 6,
        Reg1_From_Databus = 1 << 7,
        Reg1_To_Databus   = 1 << 8,
        Reg2_From_Databus = 1 << 9,
        Reg2_To_Databus   = 1 << 10,
        Reg3_From_Databus = 1 << 11,
        Reg3_To_Databus   = 1 << 12,

        Reg0_From_ControlUnit = 1 << 13,
        Reg0_To_ControlUnit   = 1 << 14,
        Reg1_From_ControlUnit = 1 << 15,
        Reg1_To_ControlUnit   = 1 << 16,
        Reg2_From_ControlUnit = 1 << 17,
        Reg2_To_ControlUnit   = 1 << 18,
        Reg3_From_ControlUnit = 1 << 19,
        Reg3_To_ControlUnit   = 1 << 20,

        ControlUnit_To_ALU      = 1 << 21,
        ALU_To_ControlUnit      = 1 << 22,
    };
    Q_ENUM(ControlPath)
    Q_DECLARE_FLAGS(ControlPaths, ControlPath)
    Q_FLAG(ControlPaths)


    enum class CpuStage{
        Fetch,
        Decode,
        Execute
    };
    Q_ENUM(CpuStage);
    explicit CPU(QObject *parent = nullptr);
    // Property
    int reg0() const {return m_registers[0];}
    int reg1() const {return m_registers[1];}
    int reg2() const {return m_registers[2];}
    int reg3() const {return m_registers[3];}
    int regO() const {return m_flags[0];} // todo connect
    int regZ() const {return m_flags[1];} // todo connect
    int regN() const {return m_flags[2];} // todo connect
    DisplayDataModes irView() const {return m_irView;}
    int pc() const {return m_pc;}
    int ir() const {return m_ir;}
    int ar() const {return m_ar;}
    QString currentMicroStepDescription() const { return m_currentDescription; }
    CpuStage stage() const { return m_stage; }
    int currentInstructionAddress() const { return m_currentInstructionAddress; }
    bool isAutoRun() const {return m_isAutoRun;}
    bool isBusy() const {return m_changeNodesStateToFinishMicrostep != 0;}
    // End Property
    void setDescription(const QString& desc);
    void setRamModel(RamModel* model);
    void setNodeModel(NodeModel* model);
    Q_INVOKABLE void runMicrostep();
    Q_INVOKABLE void setWriteTrigger(int nodeId, const QString &targetRegister);
    Q_INVOKABLE void reset(); // todo
    void setAutoRun(bool active);

signals:
    void reg0Changed();
    void reg1Changed();
    void reg2Changed();
    void reg3Changed();
    void regOChanged();
    void regZChanged();
    void regNChanged();
    void pcChanged();
    void irChanged();
    void irViewChanged();
    void arChanged();
    void microStepChanged();
    void stageChanged();
    void activateDataBusPath(QString reg, bool status);
    void controlSignalRAMChanged(QString name, bool state);
    void currentInstructionAddressChanged();
    void isAutoRunChanged();
    void isBusyChanged();
public slots:
    void onNodeStatusChanged(int nodeId, bool active);
    void onIsBusyChanged();
private:
    void handleFetch();
    void handleDecode();
    void handleExecute();
    void executeALU();
    void executeMemory();
    void executeIndirectMemory();
    void executeJump();
    int setControlPaths(ControlPaths newPaths);
    void applySignal(ControlPath path, bool isActive);
private:
    RamModel* m_ram= nullptr;
    NodeModel* m_nodeModel = nullptr;
    CpuStage m_stage{CpuStage::Fetch};
    QHash<int, QString> m_writeTriggers;

    int m_changeNodesStateToFinishMicrostep{};
    int m_microStepCounter{};
    int m_virtualData{};
    int m_registers[4] {};
    int m_pc{};
    int m_ir{};
    int m_ar{};
    int m_flags[3]{}; // 0 - overflow, 1 - zero, 2 - negative
    int m_currentInstructionAddress{};

    bool m_isAutoRun{false};
    int m_clockDelay{200};
    bool m_jumpTaken;
    int m_targetJumpAddress;


    QString m_currentDescription = "CPU Ready";
    DisplayDataModes m_irView = DisplayDataModes::BIN;
    DecodedInstruction decodedCommand{};
    ControlPaths currentControlPathState = ControlPath::NoPath;
};
Q_DECLARE_OPERATORS_FOR_FLAGS(CPU::ControlPaths)

#endif // CPU_H
