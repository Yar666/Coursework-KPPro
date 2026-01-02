import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
import QtQuick.Dialogs
Window {
    visible: true
    width: 1200
    height: 800
    color: "#172236"
    minimumWidth: width
    maximumWidth: width
    minimumHeight: height
    maximumHeight: height


    StackView{
        id: stack
        anchors.fill: parent
        initialItem: processorPage
    }

    MemoryWindowController {
        id: memoryWindowController
        ramModelContext: ramModel
    }
    Popup {
        id: root
        width: 500
        height: 600
        anchors.centerIn: Overlay.overlay
        modal: true
        focus: true
        onOpened: refreshList()

        function refreshList() {
            programListModel.clear()
            var list = programDB.getPrograms()
            for(var i=0; i<list.length; i++) {
                programListModel.append(list[i])
            }
        }

        background: Rectangle {
            color: "#1f293a"
            border.color: "#30363d"
            radius: 10
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 15

            Text {
                text: "Program Library"
                color: "white"
                font.pixelSize: 22
                font.bold: true
            }
            ListView {
                id: listView
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true

                model: ListModel { id: programListModel }

                delegate: Rectangle {
                    width: listView.width
                    height: 60
                    color: ma.containsMouse || listView.currentIndex === index ? "#30363d" : "transparent"
                    radius: 5

                    MouseArea {
                        id: ma
                        anchors.fill: parent
                        hoverEnabled: true
                        onClicked: listView.currentIndex = index
                    }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 5
                        spacing: 2

                        Text {
                            text: model.name
                            color: "white"
                            font.bold: true
                            font.pixelSize: 16
                        }
                        Text {
                            text: model.description
                            color: "#94a3b8"
                            font.pixelSize: 13
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }
                }
            }
            RowLayout {
                Layout.fillWidth: true
                Button {
                    text: "Load"
                    Layout.fillWidth: true
                    enabled: listView.currentIndex !== -1
                    onClicked: {
                        var id = programListModel.get(listView.currentIndex).id
                        programDB.loadProgram(id, ramModel, CPU)
                        CPU.reset()
                        root.close()
                    }
                }
            }
        }
    }

    Component{
        id: processorPage
        Page{
            property int cpu_and_ram_height: 580
            background: Rectangle {
                color: "#172236"
            }
            header: ToolBar{
                palette.button: "#2D3848"
                palette.buttonText: "white"
                palette.windowText: "white"
                palette.text: "white"
                background: Rectangle {
                    color: "#172236"
                }
                RowLayout{
                    spacing: 10
                    ToolButton{
                        width: 20
                        height: 20
                        contentItem: Rectangle{
                            anchors.fill: parent
                            color: "transparent"
                            border.color: "green"
                            border.width: 1
                            Image {
                                anchors.centerIn: parent
                                source: "qrc:/play_button.png"
                                fillMode: Image.PreserveAspectFit
                                width: 15
                                height: 15
                            }
                        }
                        onClicked: {
                            CPU.runMicrostep();
                        }
                    }
                    RowLayout{
                        id: stageDisplay
                        Layout.fillHeight: true
                        state: "Fetch"
                        spacing: 0
                        Rectangle {
                            Layout.fillHeight: true
                            Layout.preferredWidth: 60
                            border.width: 2
                            border.color: "blue"
                            color: stageDisplay.state==="Fetch" ? "cyan" : "transparent"
                            Text{
                                anchors.centerIn: parent
                                text: "FETCH"
                                color: stageDisplay.state==="Fetch" ? "white" : "lightblue"
                            }
                        }
                        Rectangle {
                            Layout.fillHeight: true
                            Layout.preferredWidth: 60
                            border.width: 2
                            border.color: "blue"
                            color: stageDisplay.state==="Decode" ? "cyan" : "transparent"
                            Text{
                                anchors.centerIn: parent
                                text: "DECODE"
                                color: stageDisplay.state==="Decode" ? "white" : "lightblue"
                            }
                        }
                        Rectangle {
                            Layout.fillHeight: true
                            Layout.preferredWidth: 60
                            border.width: 2
                            border.color: "blue"
                            color: stageDisplay.state==="Execute" ? "cyan" : "transparent"
                            Text{
                                anchors.centerIn: parent
                                text: "EXECUTE"
                                color: stageDisplay.state==="Execute" ? "white" : "lightblue"
                            }
                        }
                    }
                    ToolButton {
                        text: "Programs"
                        // icon.source: "qrc:/icons/library.png"
                        onClicked: root.open()
                    }
                    ToolButton{

                        text: "Extended memory"
                        onClicked: {
                            memoryWindowController.open()
                        }
                    }
                    Switch{
                        id: autoClockSwitch
                        text: "Auto clock"
                        checked: CPU.isAutoRun
                        onToggled: CPU.isAutoRun = checked
                    }
                }
            }
            ColumnLayout{
                anchors.fill: parent
                spacing: 0
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 50
                    color: "#0d1117"
                    border.color: "#30363d"
                    border.width: 1

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 20
                        anchors.rightMargin: 20
                        spacing: 15

                        Rectangle {
                            width: 40
                            height: 18
                            radius: 4
                            color: "#238636"
                            Text {
                                anchors.centerIn: parent
                                text: "CPU"
                                color: "white"
                                font.pixelSize: 11
                                font.bold: true
                            }
                        }

                        Text {
                            id: infoText
                            Layout.fillWidth: true
                            text: CPU.currentMicroStepDescription
                            color: "white"
                            font.family: "Courier New"
                            font.pixelSize: 18
                            verticalAlignment: Text.AlignVCenter
                            elide: Text.ElideRight
                            Behavior on text {
                                SequentialAnimation {
                                    NumberAnimation { target: infoText; property: "opacity"; to: 0; duration: 50 }
                                    PropertyAction { target: infoText; property: "text" }
                                    NumberAnimation { target: infoText; property: "opacity"; to: 1; duration: 150 }
                                }
                            }
                        }
                    }
                }
                Item{
                    id: cpuAndRAMContainer
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    RowLayout{
                        anchors.centerIn: parent
                        spacing: 130
                        Cpu {
                            id: cpu
                            height: cpu_and_ram_height
                        }
                        Ram {
                            id: ram
                            Layout.preferredHeight: cpu_and_ram_height
                            Layout.preferredWidth: 350
                            _ramModel: ramModel
                        }
                    }
                }
            }
            Component.onCompleted: {
                Qt.callLater(function(){
                    cpu.setupWires();
                    setupWires();
                    Qt.callLater(function(){
                        CPU.setWriteTrigger(cpu.registerCell0.topNodeId, "Register0");
                        CPU.setWriteTrigger(cpu.registerCell1.topNodeId, "Register1");
                        CPU.setWriteTrigger(cpu.registerCell2.topNodeId, "Register2");
                        CPU.setWriteTrigger(cpu.registerCell3.topNodeId, "Register3");

                        CPU.setWriteTrigger(cpu.registerCell0.bottomNodeId, "Register0");
                        CPU.setWriteTrigger(cpu.registerCell1.bottomNodeId, "Register1");
                        CPU.setWriteTrigger(cpu.registerCell2.bottomNodeId, "Register2");
                        CPU.setWriteTrigger(cpu.registerCell3.bottomNodeId, "Register3");

                        CPU.setWriteTrigger(cpu.controlUnit.instructionRegisterCell.rightNodeId, "IR");
                        CPU.setWriteTrigger(ram.addressBusNodeId, "AddressBus");
                        CPU.setWriteTrigger(ram.readEnableNodeId, "ReadEnable");
                        CPU.setWriteTrigger(ram.writeEnableNodeId, "WriteEnable");
                        CPU.setWriteTrigger(cpu.controlUnit.addressRegisterCell.leftNodeId, "AddressRegister");
                        CPU.setWriteTrigger(ram.dataBusNodeId, "RAM");
                        CPU.setWriteTrigger(cpu.controlUnit.resultNodeId, "CU");
                        CPU.setWriteTrigger(cpu.controlUnit.reg0OperandNodeId, "CU");
                        CPU.setWriteTrigger(cpu.controlUnit.reg1OperandNodeId, "CU");
                        CPU.setWriteTrigger(cpu.controlUnit.reg2OperandNodeId, "CU");
                        CPU.setWriteTrigger(cpu.controlUnit.reg3OperandNodeId, "CU");

                        CPU.setWriteTrigger(cpu.alu.leftOperandNodeId, "ALU");
                        CPU.setWriteTrigger(cpu.alu.rightOperandNodeId, "ALU");
                    });
                })
            }
            function setupWires(){
                Qt.callLater(function(){
                    //CPU.connectRegister(cpu.registerCell0.regText) // TODO соеденить данные регистров с их отображением
                    var _a = addNodeFromItem(ram, "DataBus", 200, -7);
                    graphModel1.connectNodes(200, cpu.dataBusNodeId);

                    var _b = addNodeFromItem(cpu.controlUnit, "AddressBus", 202);
                    _a = ram.getConnectionPoint("AddressBus", 201);
                    graphModel1.addNode(201, Qt.point(_a.x-7, _b.y));
                    graphModel1.connectNodes(202, 201);

                    _a = addNodeFromItem(ram, "WriteEnable",203, -7);
                    graphModel1.connectNodes(cpu.writeEnableNodeId, 203);

                    _a = addNodeFromItem(ram, "ReadEnable",204,-7);
                    graphModel1.connectNodes(cpu.readEnableNodeId, 204);
                })
            }
            function addNodeFromItem(item,connectionPointName, nodeId, dispX=0,dispY=0) {
                var pt = item.getConnectionPoint(connectionPointName, nodeId);
                pt.x += dispX
                pt.y += dispY
                graphModel1.addNode(nodeId, Qt.point(pt.x, pt.y));
                console.log("Node added " + nodeId + " to: (" + pt.x + ", " + pt.y + ")");
                return Qt.point(pt.x, pt.y);
            }
            Connections {
                target: CPU
                function onActivateDataBusPath(path, status) {
                    var defaultBusNode = ram.dataBusNodeId;
                    var config = {
                        "IR": {reg: "InstructionReg", node: defaultBusNode},
                        "PC_to_AR": {reg: null, node: cpu.controlUnit.programCounterregisterCell.bottomNodeId},

                        "Reg0_From_Databus":    {reg: "Register0", node: defaultBusNode},
                        "Reg0_To_Databus":      {reg: "Register0", node: cpu.registerCell0.topNodeId},
                        "Reg1_From_Databus":    {reg: "Register1", node: defaultBusNode},
                        "Reg1_To_Databus":      {reg: "Register1", node: cpu.registerCell1.topNodeId},
                        "Reg2_From_Databus":    {reg: "Register2", node: defaultBusNode},
                        "Reg2_To_Databus":      {reg: "Register2", node: cpu.registerCell2.topNodeId},
                        "Reg3_From_Databus":    {reg: "Register3", node: defaultBusNode},
                        "Reg3_To_Databus":      {reg: "Register3", node: cpu.registerCell3.topNodeId},

                        "Reg0_From_ControlUnit":{reg: null, node: cpu.controlUnit.reg0OperandNodeId},
                        "Reg0_To_ControlUnit":  {reg: null, node: cpu.registerCell0.bottomNodeId},
                        "Reg1_From_ControlUnit":{reg: null, node: cpu.controlUnit.reg1OperandNodeId},
                        "Reg1_To_ControlUnit":  {reg: null, node: cpu.registerCell1.bottomNodeId},
                        "Reg2_From_ControlUnit":{reg: null, node: cpu.controlUnit.reg2OperandNodeId},
                        "Reg2_To_ControlUnit":  {reg: null, node: cpu.registerCell2.bottomNodeId},
                        "Reg3_From_ControlUnit":{reg: null, node: cpu.controlUnit.reg3OperandNodeId},
                        "Reg3_To_ControlUnit":  {reg: null, node: cpu.registerCell3.bottomNodeId},

                        "ControlUnit_To_ALU": {reg: null, node: [
                                cpu.controlUnit.leftOperandNodeId,
                                cpu.controlUnit.rightOperandNodeId
                            ]},
                        "ALU_To_ControlUnit": {reg: null, node: cpu.alu.resultNodeId},
                    }
                    var item = config[path];
                    if(item){
                        var nodesToToggle = [].concat(item.node);
                        if(item.reg){
                            cpu.provideDataBusConnectionToRegX(item.reg);
                        }
                        nodesToToggle.forEach(function(targetNodeId) {
                            if (status === true) {
                                graphModel1.activateNode(targetNodeId);
                            } else {
                                graphModel1.deactivateNode(targetNodeId);
                            }
                        });
                    } else {
                        console.log("Unknown path " + path)
                    }

                }

                function onControlSignalRAMChanged(signalName, active) {
                    if (signalName === "AddressBus") {
                        if(active === true){
                            graphModel1.activateNode(cpu.controlUnit.addressBusNodeId)
                        } else {
                            graphModel1.deactivateNode(cpu.controlUnit.addressBusNodeId)
                        }
                    }else if (signalName === "ReadEnable") {
                        if(active === true){
                            graphModel1.activateNode(cpu.controlUnit.readEnableNodeId)
                        } else {
                            graphModel1.deactivateNode(cpu.controlUnit.readEnableNodeId)
                        }
                    }else if (signalName === "WriteEnable") {
                        if(active === true){
                            graphModel1.activateNode(cpu.controlUnit.writeEnableNodeId)
                        } else {
                            graphModel1.deactivateNode(cpu.controlUnit.writeEnableNodeId)
                        }
                    }
                }

                function onStageChanged() {
                    if (CPU.stage === 0) stageDisplay.state = "Fetch"
                    else if (CPU.stage === 1) stageDisplay.state = "Decode"
                    else stageDisplay.state = "Execute"
                }
            }
            Connections {
                target: programDB
                function onErrorOccurred(title, message) {
                    errorDialog.title = title
                    errorDialog.text = message
                    errorDialog.open()
                }
            }
            MessageDialog {
                id: errorDialog
                buttons: MessageDialog.Ok
            }
        }
    }
    Wire{
        id: _wire
        model: graphModel1.wireModel
        graphModel: graphModel1
    }
}
