import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
RowLayout{
    id: byteCell
    property string byteVal: ""
    property string byteDescripton: ""
    property int leftNodeId: -1
    property bool _animationReady: false
    function getConnectionPoint(pointConnectionName, nodeId = -1) {
        if(pointConnectionName === "Left"){
            leftNodeId = nodeId === -1 ? topNodeId : nodeId
            return leftConnectionPoint.mapToItem(null, 0, 0);
        }
        console.log("Unknown point connection " + pointConnectionName)
    }
    onByteValChanged:{if(_animationReady) byteChangedAnimation.start()}
    SequentialAnimation{
        id: byteChangedAnimation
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
    Rectangle{
        id: _wrapper
        Layout.preferredWidth: 25
        Layout.preferredHeight: 25
        color:"transparent"
        border.color: "white"
        border.width: 2
        Text{
            anchors.centerIn:parent
            color: "white"
            font.pixelSize: 18
            text:byteCell.byteVal
        }
        Item {
            id: leftConnectionPoint
            width: 1
            height: 1
            x: 0; y:parent.height/2
        }
    }
    Text{
        color: "white"
        font.pixelSize: 18
        text:byteCell.byteDescripton
    }
    Component.onCompleted: {
        Qt.callLater(function(){
            _animationReady = true
        })
    }
}
