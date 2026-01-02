import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Shapes
import QtQuick.Layouts 
import QtQuick.Window 2.15
import com.mycpu.types 1.0
Rectangle{
    id: ramLine
    color:"transparent"
    property real dataRectangleBorderWidth: 2
    property string cellAddress: "Unknown"
    property string cellData: "Unknown"
    property int rawData: 0
    property bool isCurrentInstruction: false
    property bool isDataAccess: false
    property bool showDisplayMode: true
    property bool _animationReady: false
    onRawDataChanged:{if(_animationReady) ramChangedAnimation.start()}
    property int currentMode: AppTypes.BIN
    SequentialAnimation{
        id: ramChangedAnimation
        ColorAnimation {
            target: _dataRectangle
            property: "color"
            to: "#E65100"
            duration: 500
        }
        PauseAnimation {
            duration: 1000
        }
        ColorAnimation {
            target: _dataRectangle
            property: "color"
            to: "transparent"
            duration: 500
        }
    }
    RowLayout{
        Layout.fillWidth: true
        Rectangle{
            Layout.preferredWidth: ramLine.width*0.25
            Layout.preferredHeight: ramLine.height
            color:"transparent"
            Text{
                anchors.centerIn: parent
                text: ramLine.cellAddress
                color: "white"
                font.pixelSize: 20
            }
        }
        Rectangle{
            id: _dataRectangle
            Layout.preferredWidth: ramLine.width*0.49
            Layout.preferredHeight: ramLine.height
            color:"transparent"
            border.color: ramLine.isDataAccess ? "#00FF00" : "white"
            border.width: dataRectangleBorderWidth
            Text{
                anchors.centerIn: parent
                text: ramLine.cellData
                color: "white"
                font.pixelSize: 20
            }
        }
        Rectangle{
            Layout.preferredWidth: ramLine.width*0.08
            Layout.preferredHeight: ramLine.height
            color:"transparent"
            Text{
                anchors.centerIn: parent
                text: ramLine.isCurrentInstruction ? "<" : ""
                color: "red"
                font.pixelSize: 20
                font.bold: true
            }
        }
        Rectangle{
            Layout.preferredWidth: ramLine.width*0.15
            Layout.preferredHeight: ramLine.height
            color:"transparent"
            id: displayModeBtn
            state: {
                if (ramLine.currentMode === AppTypes.DEC) return "DEC"
                if (ramLine.currentMode === AppTypes.HEX) return "HEX"
                if (ramLine.currentMode === AppTypes.ASM) return "ASM"
                return "BIN"
            }
            states: [
                State { name: "DEC" },
                State { name: "HEX" },
                State { name: "BIN" },
                State { name: "ASM" }
            ]
            Rectangle{
                visible: showDisplayMode
                anchors.fill: parent
                color: "transparent"
                property string text: "BIN"
                Text {
                    text: displayModeBtn.state.toLowerCase()
                    anchors.fill: parent
                    color: "white"
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                MouseArea{
                    anchors.fill: parent

                    onClicked: {
                        var nextMode;
                        if (ramLine.currentMode === AppTypes.DEC) {
                            nextMode = AppTypes.HEX
                        } else if (ramLine.currentMode === AppTypes.HEX) {
                            nextMode = AppTypes.BIN
                        } else if (ramLine.currentMode === AppTypes.BIN) {
                            nextMode = AppTypes.ASM
                        } else {
                            nextMode = AppTypes.DEC
                        }
                        ramModel.setModeDisplay(ramLine.cellAddress, nextMode)
                    }
                }
            }
        }  
    }
    Component.onCompleted: {
        Qt.callLater(function(){
            _animationReady = true
        })
    }
}
