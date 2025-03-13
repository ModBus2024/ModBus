import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Window 2.0
import ModBus.FormatHelper 1.0
import Style 1.0

ApplicationWindow
{
    width: FormatHelper.getWindowSize(0)
    height: FormatHelper.getWindowSize(1)
    visible: true

    // MainBackground Rectangle
    Rectangle
    {
        id: rootContainerRectId
        anchors.fill: parent
        color: Style.background_bar
    }

    // Hide default top header bar of window
    flags: Qt.FramelessWindowHint | Qt.Window

    // property var refApp: NULL
    // Resize
    // Repeater
    // {
    //     model:
    //     [
    //         { edge: Qt.LeftEdge,   x: 0, y: 0, w: 5, h: refApp.height, cursor: Qt.SizeHorCursor },
    //         { edge: Qt.RightEdge,  x: refApp.width - 5, y: 0, w: 5, h: refApp.height, cursor: Qt.SizeHorCursor },
    //         { edge: Qt.TopEdge,    x: 0, y: 0, w: refApp.width, h: 5, cursor: Qt.SizeVerCursor },
    //         { edge: Qt.BottomEdge, x: 0, y: refApp.height - 5, w: refApp.width, h: 5, cursor: Qt.SizeVerCursor },
    //         { edge: Qt.TopLeftCorner,    x: 0, y: 0, w: 10, h: 10, cursor: Qt.SizeFDiagCursor },
    //         { edge: Qt.TopRightCorner,   x: refApp.width - 10, y: 0, w: 10, h: 10, cursor: Qt.SizeBDiagCursor },
    //         { edge: Qt.BottomLeftCorner, x: 0, y: refApp.height - 10, w: 10, h: 10, cursor: Qt.SizeBDiagCursor },
    //         { edge: Qt.BottomRightCorner, x: refApp.width - 10, y: refApp.height - 10, w: 10, h: 10, cursor: Qt.SizeFDiagCursor }
    //     ]

    //     delegate: MouseArea
    //     {
    //         x: modelData.x
    //         y: modelData.y
    //         width: modelData.w
    //         height: modelData.h
    //         cursorShape: modelData.cursor
    //         onPressed: refApp.startSystemResize(modelData.edge)
    //     }
    // }

    // Center the window in the primary screen (Native env only)
    Component.onCompleted: {
        x = Screen.width / 2 - width / 2
        y = Screen.height / 2 - height / 2
    }
}
