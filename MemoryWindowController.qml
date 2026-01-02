import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import QtQuick.Layouts
Item {
    id: controller
    
    function open() {
        if (isWindowedMode) {
            externalWindow.show()
            externalWindow.raise()
        } else {
            overlayPopup.open()
        }
    }
    
    property var ramModelContext 
    property bool isWindowedMode: false
    
    ExtendedMemoryView {
        id: memoryView
        visible: true 
        ramModelContext: controller.ramModelContext
        isWindowed: controller.isWindowedMode
        
        onWindowModeToggled: (state) => {
                                 controller.isWindowedMode = state
                                 controller.updateParent()
                             }
    }
    
    Popup {
        id: overlayPopup
        parent: Overlay.overlay
        x: Math.round((parent.width - width) / 2)
        y: Math.round((parent.height - height) / 2)
        width: 1100
        height: 800
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        
        background: Rectangle {
            color: "transparent"
            border.color: "#444"
            radius: 5
        }
        
    }
    
    Window {
        id: externalWindow
        width: 800
        height: 600
        title: "Extended Memory Map"
        color: "#172236"
        flags: Qt.Window
        transientParent: null
    }
    
    function updateParent() {
        if (isWindowedMode) {
            overlayPopup.close()
            memoryView.parent = externalWindow.contentItem
            externalWindow.show()
        } else {
            externalWindow.hide()
            memoryView.parent = overlayPopup.contentItem
            overlayPopup.open()
        }
    }
    
    Component.onCompleted: {
        memoryView.parent = overlayPopup.contentItem
    }
}
