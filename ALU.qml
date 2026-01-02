import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
Shape{
    id: _alu
    property int leftOperandNodeId: -1
    property int rightOperandNodeId: -1
    property int resultNodeId: -1
    function getConnectionPoint(pointConnectionName, nodeId = -1) {
        if(pointConnectionName === "LeftOperand"){
            leftOperandNodeId = nodeId === -1 ? leftOperandNodeId : nodeId
            return leftOperandConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "RightOperand"){
            rightOperandNodeId = nodeId === -1 ? rightOperandNodeId : nodeId
            return rightOperandConnectionPoint.mapToItem(null, 0, 0);
        } else if(pointConnectionName === "Result"){
            resultNodeId = nodeId === -1 ? resultNodeId : nodeId
            return operationResultConnectionPoint.mapToItem(null, 0, 0);
        }
        console.log("Unknown point connection " + pointConnectionName)
    }
    Item {
        id: leftOperandConnectionPoint
        width: 1
        height: 1
        x: alu.width*0.15; y:0
    }
    Item {
        id: rightOperandConnectionPoint
        width: 1
        height: 1
        x: alu.width*0.85; y:0
    }
    ShapePath{
        fillColor: "transparent"
        strokeWidth: 4
        
        startX: 0
        startY: 0
        PathLine{x: alu.width*0.3; y:0}
        PathLine{x: alu.width*0.5; y:alu.height*0.35}
        PathLine{x: alu.width*0.7; y:0}
        PathLine{x: alu.width; y:0}
        PathLine{x: alu.width*0.6; y:alu.height}
        PathLine{x: alu.width*0.4; y:alu.height}
        PathLine{x: 0; y:0}
    }
    Item {
        id: operationResultConnectionPoint
        width: 1
        height: 1
        x: alu.width/2; y:alu.height
    }
    Text{
        text: "ALU"
        anchors.centerIn: parent
        color: "white"
        font.pixelSize: 38
        font.bold: true
    }
}
