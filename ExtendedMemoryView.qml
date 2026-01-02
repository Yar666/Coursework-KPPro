import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
Item {
    id: root
    anchors.fill: parent
    property var ramModelContext
    property bool isWindowed: false
    signal windowModeToggled(bool state)
    
    readonly property int cellHeight: 35
    readonly property int cellWidth: 350
    readonly property int headerHeight: 30
    readonly property int topBarHeight: 50

    property int availableHeight: height - topBarHeight - headerHeight
    
    property int rowsPerColumn: Math.max(1, Math.floor(availableHeight / cellHeight))
    
    Rectangle {
        anchors.fill: parent
        color: "#0d1117"
        
        ColumnLayout {
            anchors.fill: parent
            spacing: 0
            
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: root.topBarHeight
                color: "#161b22"
                border.color: "#30363d"
                border.width: 1
                z: 2
                
                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 10
                    
                    Text {
                        text: "Extended Memory (0x00 - 0xFF)"
                        color: "white"
                        font.bold: true
                        font.pixelSize: 16
                        Layout.fillWidth: true
                    }
                    
                    Text {
                        text: "Rows: " + root.rowsPerColumn
                        color: "gray"
                        font.pixelSize: 12
                    }
                    
                    Switch {
                        text: "Windowed"
                        checked: root.isWindowed
                        onToggled: root.windowModeToggled(checked)
                        palette.windowText: "white"
                    }
                }
            }
            

            Flickable {
                id: horizontalScroll
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                contentWidth: gridView.width
                contentHeight: gridView.height + root.headerHeight
                boundsBehavior: Flickable.StopAtBounds
                flickableDirection: Flickable.HorizontalFlick
                
                Item {
                    id: contentContainer
                    width: gridView.width
                    height: gridView.height + root.headerHeight
                    readonly property int totalItems: root.ramModelContext.getAmountOfCell() + 1
                    readonly property int columnsCount: Math.ceil(totalItems / root.rowsPerColumn)
                    Row {
                        id: headersRow
                        y: 0
                        height: root.headerHeight
                        Repeater {
                            model: contentContainer.columnsCount
                            RamLine {
                                width: root.cellWidth
                                height: root.headerHeight
                                dataRectangleBorderWidth: 0
                                showDisplayMode: false
                                cellAddress: "Address"
                                cellData: "Data"

                                Rectangle {
                                    anchors.bottom: parent.bottom
                                    width: parent.width
                                    height: 1
                                    color: "gray"
                                }
                            }
                        }
                    }
                    
                    GridView {
                        id: gridView
                        y: root.headerHeight
                        height: (root.rowsPerColumn * root.cellHeight)
                        
                        width: contentContainer.columnsCount * root.cellWidth
                        
                        cellWidth: root.cellWidth
                        cellHeight: root.cellHeight
                        flow: GridView.FlowTopToBottom
                        interactive: false
                        
                        model: root.ramModelContext
                        delegate: RamLine {
                            width: gridView.cellWidth
                            height: gridView.cellHeight
                            
                            cellAddress: model.address
                            cellData: dataFormatter.formatValue(model.displayMode, model.data)
                            rawData: model.data
                            currentMode: model.displayMode
                            
                            isCurrentInstruction: CPU.currentInstructionAddress === model.address
                            isDataAccess: (CPU.ar === model.address) && (CPU.stage !== 0)
                            
                            Rectangle {
                                anchors.fill: parent
                                anchors.margins: 1
                                color: "transparent"
                                border.color: "#FF8C00"
                                border.width: 1
                                visible: model.address < 16
                            }
                        }
                    }
                }
                
                ScrollBar.horizontal: ScrollBar {
                    policy: ScrollBar.AsNeeded
                    active: true
                }
            }
        }
    }
}
