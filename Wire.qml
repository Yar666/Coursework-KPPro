import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
Repeater{
    property var graphModel;
    Rectangle {
        id: wire
        x: model.startPos.x
        y: model.startPos.y

        height: 7
        width: model.isVisible ? Math.sqrt(Math.pow(model.endPos.x - model.startPos.x, 2) +
                         Math.pow(model.endPos.y - model.startPos.y, 2)) + height: 0

        readonly property real rotationCenterX: height/2
        readonly property real rotationCenterY: height/2
        property bool _DEBUG: false
        transform: [
            Rotation {
                origin.x: wire.rotationCenterX
                origin.y: wire.rotationCenterY

                angle: Math.atan2(model.endPos.y - model.startPos.y,
                                  model.endPos.x - model.startPos.x) * 180 / Math.PI
            }
        ]
        
        property bool forwardDirection: model.forwardDirection
        property bool active: model.isWireActive
        property int animationTime: model.isVisible ? width*1.5 : 0
        // property int animationTime: 1
        property real flowPos: 0.0
        property int flowLeft: 0
        property int flowRight: 0
        color: "gray"
        state: "Reset"
        states: [
            State {
                name: "Reset"
                PropertyChanges {
                    target: wire
                    flowLeft: model.forwardDirection ? 0 : width
                    flowRight: model.forwardDirection ? 0 : width
                }
            },
            State {
                name: "Enabled"
                PropertyChanges {
                    target: wire
                    flowRight:  model.forwardDirection ? width : width
                    flowLeft: model.forwardDirection ? 0 : 0
                }
            },
            State {
                name: "Disabled"
                PropertyChanges {
                    target: wire
                    flowLeft:  model.forwardDirection ? width : 0
                    flowRight: model.forwardDirection ? width : 0
                }
            }
        ]
        transitions:[
            Transition {
                from: "Reset"
                to: "Enabled"
                NumberAnimation {
                    target: wire
                    property: model.forwardDirection ? "flowRight" : "flowLeft"
                    duration: animationTime
                }
                
                
                onRunningChanged: {
                    if (!running){
                        const endValue = model.forwardDirection ? wire.width : 0;
                        const prop = model.forwardDirection ? wire.flowRight : wire.flowLeft;
                        if (Math.abs(prop - endValue) < 0.7) {
                            graphModel.wireModel.wireFullyAnimated(model.wireId)
                            if(_DEBUG){ console.log("The animation has been successfully completed. ")}
                        } else {
                            if(_DEBUG){ console.log("The animation was interrupted.")}
                        }
                    }
                }
            },
            Transition {
                from: "Enabled"
                to: "Disabled"
                NumberAnimation {
                    target: wire
                    property: model.forwardDirection ? "flowLeft" : "flowRight"
                    duration: animationTime
                }
                onRunningChanged: {
                    if (!running){
                        const endValue = model.forwardDirection ? wire.width : 0;
                        const prop = model.forwardDirection ? wire.flowRight : wire.flowLeft;
                        if (Math.abs(prop - endValue) < 0.7) {
                            graphModel.wireModel.wireFullyAnimated(model.wireId)
                            if(_DEBUG){ console.log("The animation has been successfully completed. ")}
                        } else {
                            if(_DEBUG){ console.log("The animation was interrupted.")}
                        }
                    }
                }
            }
        ]
        Rectangle {
            id: animationActiveWire
            x: flowLeft
            width: flowRight-flowLeft
            height: parent.height
            color: "red"
        }
        onForwardDirectionChanged: {
            if(_DEBUG){console.log("Direction changed for wire", model.wireId, "=>", model.forwardDirection)}
            
            switch (state) {
            case "Reset":
                flowLeft  = model.forwardDirection ? 0 : width
                flowRight = model.forwardDirection ? 0 : width
                break
            case "Enabled":
                flowLeft  = model.forwardDirection ? 0 : width
                flowRight = model.forwardDirection ? width : 0
                break
            case "Disabled":
                flowLeft  = model.forwardDirection ? width : 0
                flowRight = model.forwardDirection ? width : 0
                break
            }
        }
        
        onActiveChanged: {
            if(_DEBUG){console.log("Forward direction " + model.forwardDirection);}
            if(state==="Disabled"){
                state = "Reset"
            }
            if (active) {
                state = "Enabled"
            } else {
                state = "Disabled"
            }
        }
        
    }
}
