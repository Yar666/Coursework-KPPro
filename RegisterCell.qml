import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
ColumnLayout{
    id: registerCell
    property int _width: 130
    property int _height: 50
    property bool isActive: false

    property string regText: ""
    property string regName: ""
    property int topNodeId: -1
    property int bottomNodeId: -1
    property int rightNodeId: -1
    property int leftNodeId: -1
    property bool _animationReady: false

    function getConnectionPoint(pointConnectionName, nodeId = -1) {
        if(pointConnectionName === "Top"){
            topNodeId = nodeId === -1 ? topNodeId : nodeId
            return topConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Bottom"){
            bottomNodeId = nodeId === -1 ? topNodeId : nodeId
            return bottomConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Right"){
            rightNodeId = nodeId === -1 ? topNodeId : nodeId
            return rightConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Left"){
            leftNodeId = nodeId === -1 ? topNodeId : nodeId
            return leftConnectionPoint.mapToItem(null, 0, 0);
        }
        console.log("Unknown point connection " + pointConnectionName)
    }
    onRegTextChanged:{if(_animationReady) registerChangedAnimation.start()}
    SequentialAnimation{
        id: registerChangedAnimation
        ColorAnimation {
            target: _wrapper
            property: "color"
            to: "#E65100"
            duration: 500
        }
        PauseAnimation {
            duration: 1000
        }
        ColorAnimation {
            target: _wrapper
            property: "color"
            to: "transparent"
            duration: 500
        }
    }
    Text{
        color: "white"
        font.pixelSize: 10
        font.bold: true
        text: registerCell.regName
    }
    Rectangle{
        id: _wrapper
        Layout.preferredWidth: _width
        Layout.preferredHeight: _height
        color: "transparent"
        border.color: "white"
        border.width: 4
        Item {
            id: topConnectionPoint
            width: 1
            height: 1
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
        }
        Item {
            id: leftConnectionPoint
            width: 1
            height: 1
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
        }
        Item {
            id: bottomConnectionPoint
            width: 1
            height: 1
            y: _wrapper.height; x:_wrapper.width/2
        }
        Item {
            id: rightConnectionPoint
            width: 1
            height: 1
            y: _wrapper.height/2; x:_wrapper.width-10
        }
        Text{
            anchors.centerIn:parent
            color: "white"
            font.pixelSize: 18
            font.bold: true
            text: registerCell.regText
        }
    }
    Component.onCompleted: {
        Qt.callLater(function(){
            _animationReady = true
        })
    }
}
