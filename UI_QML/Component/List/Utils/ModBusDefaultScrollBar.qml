import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.5
import ModBus.FormatHelper 1.0
import Common 1.0

Rectangle
{
    id: root
    // Parent flickable (List/TableView) used this scroll bar
    property var parentFlickable: null
    // Flickable Direction: Defaut is Vertical
    property int nFlickDir: Qt.Vertical

    clip: true // vu.chu: Make sure this property was set to bound scroll behavior
    visible: false
    width: 6
    color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
    radius: 3
    // Default anchors
    anchors
    {
        top: parentFlickable.top
        right: parentFlickable.right
        bottom: parentFlickable.bottom
    }

    // ScrollBar cursor
    Rectangle
    {
        id: scrollBarCursorRectId
        objectName: "contentItemScrollBar"
        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
        radius: 3
    }

    /* APIs */
    // Initialize
    function onInit()
    {
        console.log("Initlaization Called for ModBusDefaultScrollBar: ", root.objectName)
        // Setup flickable direction
        setFlickableDirection()
        // Setup Anchors
        setAnchors()
    }

    // Function set flickable direction for scroll bar
    function setFlickableDirection()
    {
        if (nFlickDir === Qt.Vertical)
        {
            console.log("Set Flickable Direction for Vertical Flick")
            root.height = parentFlickable.height
            scrollBarCursorRectId.y = parentFlickable.visibleArea.yPosition * parentFlickable.height
            scrollBarCursorRectId.height = parentFlickable.visibleArea.heightRatio * parentFlickable.height
            scrollBarCursorRectId.width = root.width
        }
        else
        {
            console.log("Set Flickable Direction for Horizontal Flick")
            root.width = parentFlickable.width
            scrollBarCursorRectId.x = parentFlickable.visibleArea.xPosition * parentFlickable.width
            scrollBarCursorRectId.width = parentFlickable.visibleArea.widthRatio * parentFlickable.width
            scrollBarCursorRectId.height = root.height
        }
    }

    // Function set anchors for this scroll bar reference with its parent flickable
    function setAnchors()
    {
        if (nFlickDir === Qt.Vertical)
        {
            console.log("Set Anchors for Vertical Flick")
            root.anchors.top = parentFlickable.top
            root.anchors.bottom = parentFlickable.bottom
            root.anchors.right = parentFlickable.right
        }
        else
        {
            console.log("Set Anchors for Horizontal Flick")
            root.anchors.left = parentFlickable.left
            root.anchors.bottom = parentFlickable.bottom
            root.anchors.right = parentFlickable.right
        }
    }

    Component.onCompleted: onInit() // Called Initialization after component create completely
}
