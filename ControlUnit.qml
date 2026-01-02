import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
Rectangle{
    id:controlUnit
    color:"transparent"
    border.color: "white"
    border.width: 4
    readonly property var byteCellO: _byteCellO
    readonly property var byteCellZ: _byteCellZ
    readonly property var byteCellN: _byteCellN
    readonly property var programCounterregisterCell: _ProgramCounterCell
    readonly property var instructionRegisterCell: _instructionRegisterCell
    readonly property var addressRegisterCell: _addressRegisterCell

    property int leftOperandNodeId: -1
    property int rightOperandNodeId: -1
    property int resultNodeId: -1

    property int reg0OperandNodeId: -1
    property int reg1OperandNodeId: -1
    property int reg2OperandNodeId: -1
    property int reg3OperandNodeId: -1


    property int addressBusNodeId: -1
    property int writeEnableNodeId: -1
    property int readEnableNodeId: -1
    function getConnectionPoint(pointConnectionName, nodeId = -1) {
        if(pointConnectionName === "LeftOperand"){
            leftOperandNodeId = nodeId === -1 ? leftOperandNodeId : nodeId
            return leftOperandConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "RightOperand"){
            rightOperandNodeId = nodeId === -1 ? rightOperandNodeId : nodeId
            return rightOperandConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Reg0"){
            reg0OperandNodeId = nodeId === -1 ? reg0OperandNodeId : nodeId
            return reg0OperandConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Reg1"){
            reg1OperandNodeId = nodeId === -1 ? reg1OperandNodeId : nodeId
            return reg1OperandConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Reg2"){
            reg2OperandNodeId = nodeId === -1 ? reg2OperandNodeId : nodeId
            return reg2OperandConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Reg3"){
            reg3OperandNodeId = nodeId === -1 ? reg3OperandNodeId : nodeId
            return reg3OperandConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Result"){
            resultNodeId = nodeId === -1 ? resultNodeId : nodeId
            return resultConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "AddressBus"){
            addressBusNodeId = nodeId === -1 ? addressBusNodeId : nodeId
            return addressBusConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "WriteEnable"){
            writeEnableNodeId = nodeId === -1 ? writeEnableNodeId : nodeId
            return writeEnableConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "ReadEnable"){
            readEnableNodeId = nodeId === -1 ? readEnableNodeId : nodeId
            return readEnableConnectionPoint.mapToItem(null, 0, 0);
        }
        console.log("Unknown point connection " + pointConnectionName)
    }
    Item {
        id: readEnableConnectionPoint
        width: 1
        height: 1
        y: controlUnit.height; x:controlUnit.width*0.7
    }
    Item {
        id: writeEnableConnectionPoint
        width: 1
        height: 1
        y: controlUnit.height; x:controlUnit.width*0.8
    }
    Item {
        id: addressBusConnectionPoint
        width: 1
        height: 1
        y: controlUnit.height*0.80; x:controlUnit.width
        Text {
            text: "Address bus"
            color: "white"
            font.pixelSize: 18
            font.bold: true

            anchors.left: parent.right
            anchors.leftMargin: 50
            anchors.top: parent.bottom
            anchors.topMargin: 5
            anchors.verticalCenter: parent.verticalCenter
        }
    }
    Item {
        id: reg0OperandConnectionPoint
        width: 1
        height: 1
        y: 0; x:controlUnit.height*0.1
    }
    Item {
        id: reg1OperandConnectionPoint
        width: 1
        height: 1
        y: 0; x:controlUnit.height*0.15
    }
    Item {
        id: reg2OperandConnectionPoint
        width: 1
        height: 1
        y: 0; x:controlUnit.height*0.20
    }
    Item {
        id: reg3OperandConnectionPoint
        width: 1
        height: 1
        y: 0; x:controlUnit.height*0.25
    }
    Item {
        id: leftOperandConnectionPoint
        width: 1
        height: 1
        x: 0; y:controlUnit.height*0.08
    }
    Item {
        id: rightOperandConnectionPoint
        width: 1
        height: 1
        x: 0; y:controlUnit.height*0.2
    }
    Item {
        id: resultConnectionPoint
        width: 1
        height: 1
        x: 0; y:controlUnit.height*0.90
    }
    RowLayout{
        anchors.fill: parent
        spacing: 20
        ColumnLayout{
            Layout.leftMargin: 30
            Layout.bottomMargin: 20
            ByteCell {
                id: _byteCellO
                byteVal: CPU.regO
                byteDescripton: "O"
            }
            ByteCell {
                id: _byteCellZ
                byteVal: CPU.regZ
                byteDescripton: "Z"
            }
            ByteCell {
                id: _byteCellN
                byteVal: CPU.regN
                byteDescripton: "N"
            }
            Item{
                Layout.preferredHeight: 20
                Layout.preferredWidth:1
            }
            
            RegisterCell {
                id: _ProgramCounterCell
                regText: dataFormatter.formatValue("BIN", CPU.pc)
                regName:"Program counter"
            }
        }
        Rectangle{
            Layout.fillHeight: true
            Layout.fillWidth: true
            color: "transparent"
            ColumnLayout{
                anchors.fill: parent
                anchors.bottomMargin: 10
                Text{
                    Layout.fillWidth: true
                    text: "CONTROL UNIT"
                    color: "white"
                    font.pixelSize: 34
                    font.bold: true
                    wrapMode: Text.Wrap
                }
                RegisterCell {
                    id: _instructionRegisterCell
                    regText: dataFormatter.formatValue(CPU.irView, CPU.ir)
                    regName:"Instruction register"
                    _width: 180
                }
                RegisterCell {
                    id: _addressRegisterCell
                    regText: dataFormatter.formatValue("BIN", CPU.ar)
                    regName:"Address register"
                    _width: 180
                }
            }
        }
        
    }
}
