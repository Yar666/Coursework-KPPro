    import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
Rectangle {
    id: ram
    color: "transparent"
    property var _ramModel;
    // border.color: "white"
    // border.width: 2
    property int dataBusNodeId: -1
    property int addressBusNodeId: -1
    property int writeEnableNodeId: -1
    property int readEnableNodeId: -1
    function getConnectionPoint(pointConnectionName, nodeId = -1) {
        if(pointConnectionName === "DataBus"){
            dataBusNodeId = nodeId === -1 ? dataBusNodeId : nodeId
            return dataBusConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "AddressBus"){
            addressBusNodeId = nodeId === -1 ? addressBusNodeId : nodeId
            return _addressBusConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "WriteEnable"){
            writeEnableNodeId = nodeId === -1 ? writeEnableNodeId : nodeId
            return writeEnableConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "ReadEnable"){
            readEnableNodeId = nodeId === -1 ? readEnableNodeId : nodeId
            return readEnableConnectionPoint.mapToItem(null, 0, 0);
        }
        console.log("Unknown point connection " + pointConnectionName)
    }
    ColumnLayout{
        anchors.fill: parent
        Text{
            Layout.alignment: Qt.AlignCenter
            text: "RAM"
            color: "white"
            font.pixelSize: 38
            font.bold: true
        }
        Rectangle {
            Layout.fillHeight: true
            Layout.fillWidth: true
            color: "black"
            radius: 10
            Item {
                id: readEnableConnectionPoint
                width: 1
                height: 1
                y: ram.height*0.87; x:0
            }
            Item {
                id: writeEnableConnectionPoint
                width: 1
                height: 1
                y: ram.height*0.82; x:0
            }
            Item {
                id: dataBusConnectionPoint
                width: 1
                height: 1
                y: ram.height*0.05; x:0
            }
            Item {
                id: _addressBusConnectionPoint
                width: 1
                height: 1
                y:0; x:0 // Y высчитывается снаружи
            }
            ColumnLayout{
                anchors.fill: parent
                spacing: 0
                RamLine {
                    Layout.fillWidth: true
                    Layout.preferredHeight: parent.height/17
                    dataRectangleBorderWidth: 0
                    showDisplayMode: false
                    cellAddress:"Address"
                    cellData: "Data"
                }
                
                Repeater{
                    model: DelegateModel {
                        id: visualModel
                        model: ram._ramModel

                        groups: [
                            DelegateModelGroup { includeByDefault: false; name: "visibleItems" }
                        ]
                        Component.onCompleted: {
                            items.setGroups(0, 16, ["visibleItems"])
                        }

                        filterOnGroup: "visibleItems"
                    }
                    RamLine {
                        // id: ramLine
                        Layout.fillWidth: true
                        Layout.preferredHeight: parent.height / 17
                        cellAddress: model.address
                        cellData:  dataFormatter.formatValue(model.displayMode, model.data)
                        rawData: model.data
                        isCurrentInstruction: CPU.currentInstructionAddress === model.address
                        isDataAccess: (CPU.ar === model.address) && (CPU.stage !== 0)
                        currentMode: model.displayMode
                    }
                }
            }
        }
    }
}
