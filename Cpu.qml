import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
Rectangle{
    id: cpu
    width: 700
    height: 550
    color: "transparent"
    radius: 10
    readonly property var controlUnit: _controlUnit
    readonly property var alu: _alu
    readonly property var registerCell0: _registerCell0
    readonly property var registerCell1: _registerCell1
    readonly property var registerCell2: _registerCell2
    readonly property var registerCell3: _registerCell3

    property int dataBusNodeId: -1
    property int writeEnableNodeId: -1
    property int readEnableNodeId: -1

    function getConnectionPoint(pointConnectionName, nodeId = -1, relateToItem=null) {
        if(pointConnectionName === "DataBus"){
            dataBusNodeId = nodeId === -1 ? dataBusNodeId : nodeId
            return dataBusConnectionPoint.mapToItem(relateToItem, 0, 0);
        } else if(pointConnectionName === "RightOperand"){
            rightOperandNodeId = nodeId === -1 ? rightOperandNodeId : nodeId
            return rightOperandConnectionPoint.mapToItem(relateToItem, 0, 0);
        } else if(pointConnectionName === "WriteEnable"){
            writeEnableNodeId = nodeId === -1 ? writeEnableNodeId : nodeId
            return writeEnableConnectionPoint.mapToItem(relateToItem, 0, 0);
        } else if(pointConnectionName === "ReadEnable"){
            readEnableNodeId = nodeId === -1 ? readEnableNodeId : nodeId
            return readEnableConnectionPoint.mapToItem(relateToItem, 0, 0);
        }
        console.log("====================Unknown point connection " + pointConnectionName)
    }
    function provideDataBusConnectionToRegX(register){
        graphModel1.resumeAllConnection()
        if(register === "Register0"){
            graphModel1.suspendNodesConnection(28, 29)
            graphModel1.suspendNodesConnection(30, 31)
            graphModel1.suspendNodesConnection(32, 33)
            graphModel1.suspendNodesConnection(34, 35)
        } else if(register === "Register1"){
            graphModel1.suspendNodesConnection(28, 29)
            graphModel1.suspendNodesConnection(30, 31)
            graphModel1.suspendNodesConnection(32, 33)
            graphModel1.suspendNodesConnection(35, 37)
        } else if(register === "Register2"){
            graphModel1.suspendNodesConnection(28, 29)
            graphModel1.suspendNodesConnection(30, 31)
            graphModel1.suspendNodesConnection(33, 35)
        } else if(register === "Register3"){
            graphModel1.suspendNodesConnection(28, 29)
            graphModel1.suspendNodesConnection(31, 33)
        } else if(register === "InstructionReg"){
            graphModel1.suspendNodesConnection(28, 31)
        } else {
            console.log("Unknown register: " + register)
        }
    }

    ColumnLayout{
        anchors.fill: parent
        Text{
            Layout.alignment: Qt.AlignCenter
            text: "CPU"
            color: "white"
            font.pixelSize: 38
            font.bold: true
        }
        Rectangle{
            radius: 10
            Layout.fillHeight: true
            Layout.fillWidth: true
            color:"black"
            Item {
                id: readEnableConnectionPoint
                width: 1
                height: 1
                y: cpu.height*0.87; x:cpu.width
                Text {
                    text: "Read enable"
                    color: "white"
                    font.pixelSize: 18
                    font.bold: true

                    anchors.left: parent.right
                    anchors.leftMargin: 10
                    anchors.top: parent.bottom
                    anchors.topMargin: 5
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                id: writeEnableConnectionPoint
                width: 1
                height: 1
                y: cpu.height*0.82; x:cpu.width
                Text {
                    text: "Write enable"
                    color: "white"
                    font.pixelSize: 18
                    font.bold: true

                    anchors.left: parent.right
                    anchors.leftMargin: 10
                    anchors.top: parent.bottom
                    anchors.topMargin: 5
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                id: dataBusConnectionPoint
                width: 1
                height: 1
                y: cpu.height*0.05; x:cpu.width
                Text {
                    text: "Data bus"
                    color: "white"
                    font.pixelSize: 18
                    font.bold: true

                    anchors.left: parent.right
                    anchors.leftMargin: 10
                    anchors.top: parent.bottom
                    anchors.topMargin: 5
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            ColumnLayout{
                anchors.fill: parent
                anchors.topMargin: 30
                anchors.rightMargin: 10
                RowLayout{
                    Layout.alignment: Qt.AlignCenter
                    spacing: 30
                    RegisterCell {
                        id: _registerCell0
                        regText: dataFormatter.formatValue("BIN", CPU.reg0)
                        regName:"Register 0"
                    }
                    RegisterCell {
                        id: _registerCell1
                        regText: dataFormatter.formatValue("BIN", CPU.reg1)
                        regName:"Register 1"
                    }
                    RegisterCell {
                        id: _registerCell2
                        regText: dataFormatter.formatValue("BIN", CPU.reg2)
                        regName:"Register 2"
                    }
                    RegisterCell {
                        id: _registerCell3
                        regText: dataFormatter.formatValue("BIN", CPU.reg3)
                        regName:"Register 3"
                    }
                }
                RowLayout{
                    Layout.alignment: Qt.AlignCenter
                    spacing:50
                    ALU {
                        id: _alu
                        Layout.preferredHeight: 130
                        Layout.preferredWidth: 185
                    }
                    
                    
                    ControlUnit {
                        id: _controlUnit
                        Layout.preferredHeight: 270
                        Layout.preferredWidth: 400
                    }
                }
            }
        }
    }
    function setupWires() {
        Qt.callLater(function(){
            // CU and ALU connection
            var _a = addNodeFromItem(cpu.controlUnit, "LeftOperand", 1, -7)
            var _b = addNodeFromItem(cpu.controlUnit, "RightOperand", 2, -7)
            var _c = addNodeFromItem(cpu.alu, "LeftOperand", 3, 0, -7)
            var _d = addNodeFromItem(cpu.alu, "RightOperand", 4, 0, -7)
            graphModel1.addNode(5, Qt.point(_c.x, _a.y));
            graphModel1.addNode(6, Qt.point(_d.x, _b.y));
            graphModel1.connectNodes(1, 5)
            graphModel1.connectNodes(5, 3)
            graphModel1.connectNodes(2, 6)
            graphModel1.connectNodes(6, 4)
            // End of CU and ALU connection

            // Register and CU connection
            _a = addNodeFromItem(_registerCell0, "Bottom", 7)
            _b = addNodeFromItem(cpu.controlUnit, "Reg0", 8, 0, -7)

            graphModel1.addNode(9,  Qt.point(_a.x, _a.y+((_b.y-_a.y)/1.4)));
            graphModel1.addNode(10, Qt.point(_b.x, _a.y+((_b.y-_a.y)/1.4)));
            graphModel1.connectNodes(7, 9)
            graphModel1.connectNodes(9, 10)
            graphModel1.connectNodes(10, 8)

            _c = addNodeFromItem(_registerCell1, "Bottom", 11)
            _d = addNodeFromItem(cpu.controlUnit, "Reg1", 12, 0, -7)
            graphModel1.addNode(13,  Qt.point(_c.x, _c.y+((_d.y-_c.y)/2.2)));
            graphModel1.addNode(14, Qt.point(_d.x, _c.y+((_d.y-_c.y)/2.2)));
            graphModel1.connectNodes(11, 13)
            graphModel1.connectNodes(13, 14)
            graphModel1.connectNodes(14, 12)

            _a = addNodeFromItem(_registerCell2, "Bottom", 15)
            _b = addNodeFromItem(cpu.controlUnit, "Reg2", 16, 0, -7)
            graphModel1.addNode(17,  Qt.point(_a.x, _a.y+((_b.y-_a.y)/2.2)));
            graphModel1.addNode(18, Qt.point(_b.x, _a.y+((_b.y-_a.y)/2.2)));
            graphModel1.connectNodes(15, 17)
            graphModel1.connectNodes(17, 18)
            graphModel1.connectNodes(18, 16)

            _c = addNodeFromItem(_registerCell3, "Bottom", 19)
            _d = addNodeFromItem(cpu.controlUnit, "Reg3", 20, 0, -7)
            graphModel1.addNode(21,  Qt.point(_c.x, _c.y+((_d.y-_c.y)/1.4)));
            graphModel1.addNode(22, Qt.point(_d.x, _c.y+((_d.y-_c.y)/1.4)));
            graphModel1.connectNodes(19, 21)
            graphModel1.connectNodes(21, 22)
            graphModel1.connectNodes(22, 20)
            // End of Register and CU connection

            // Result of ALU an CU connection
            _a = addNodeFromItem(_alu, "Result", 23)
            _b = addNodeFromItem(_controlUnit, "Result", 24, -7)
            graphModel1.addNode(25, Qt.point(_a.x, _b.y));
            graphModel1.connectNodes(23, 25)
            graphModel1.connectNodes(25, 24)
            // End of result of ALU an CU connection

            // Connection of the data bus to the registers
            _c = addNodeFromItem(cpu, "DataBus", 26)
            _d = addNodeFromItem(_controlUnit.instructionRegisterCell, "Right", 27, 7)
            graphModel1.addNode(28,  Qt.point(_c.x-((_c.x-_d.x)/3), _c.y));
            graphModel1.addNode(29,  Qt.point(_c.x-((_c.x-_d.x)/3), _d.y));

            graphModel1.connectNodes(28, 29)
            graphModel1.connectNodes(29, 27)

            _a = addNodeFromItem(_registerCell3, "Top", 30, 0, -7)
            graphModel1.addNode(31, Qt.point(_a.x, _c.y))


            _a = addNodeFromItem(_registerCell2, "Top", 32, 0, -7)
            graphModel1.addNode(33, Qt.point(_a.x, _c.y))


            _a = addNodeFromItem(_registerCell1, "Top", 34, 0, -7)
            graphModel1.addNode(35, Qt.point(_a.x, _c.y))


            _a = addNodeFromItem(_registerCell0, "Top", 36, 0, -7)
            graphModel1.addNode(37, Qt.point(_a.x, _c.y))


            graphModel1.connectNodes(30, 31)
            graphModel1.connectNodes(33, 32)
            graphModel1.connectNodes(35, 34)
            graphModel1.connectNodes(37, 36)

            graphModel1.connectNodes(35, 37)
            graphModel1.connectNodes(33, 35)
            graphModel1.connectNodes(31, 33)
            graphModel1.connectNodes(28, 31)
            graphModel1.connectNodes(28, 26)
            // End of Connection of the data bus to the registers

            // PC connection and address register
            _a = addNodeFromItem(_controlUnit.programCounterregisterCell, "Bottom", 38)
            _b = addNodeFromItem(_controlUnit.addressRegisterCell, "Left", 39, -7)
            graphModel1.addNode(40, Qt.point(_a.x, _b.y))
            graphModel1.connectNodes(38, 40)
            graphModel1.connectNodes(40, 39)
            // End of PC connection and address register

            _a = addNodeFromItem(_controlUnit, "WriteEnable", 41)
            _b = addNodeFromItem(cpu, "WriteEnable", 42)
            graphModel1.addNode(43, Qt.point(_a.x, _b.y))
            graphModel1.connectNodes(41, 43)
            graphModel1.connectNodes(43, 42)

            _a = addNodeFromItem(_controlUnit, "ReadEnable", 44)
            _b = addNodeFromItem(cpu, "ReadEnable", 45)
            graphModel1.addNode(46, Qt.point(_a.x, _b.y))
            graphModel1.connectNodes(44, 46)
            graphModel1.connectNodes(46, 45)
        })

    }
}
