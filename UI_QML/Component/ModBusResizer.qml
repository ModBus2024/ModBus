import QtQuick 2.15

Repeater
{
    property var sourceWindow: NULL

    model:
    [
        { edge: Qt.LeftEdge,   x: 0, y: 0, w: 5, h: sourceWindow.height, cursor: Qt.SizeHorCursor },
        { edge: Qt.RightEdge,  x: sourceWindow.width - 5, y: 0, w: 5, h: sourceWindow.height, cursor: Qt.SizeHorCursor },
        { edge: Qt.TopEdge,    x: 0, y: 0, w: sourceWindow.width, h: 5, cursor: Qt.SizeVerCursor },
        { edge: Qt.BottomEdge, x: 0, y: sourceWindow.height - 5, w: sourceWindow.width, h: 5, cursor: Qt.SizeVerCursor },
        { edge: Qt.TopEdge | Qt.LeftEdge,    x: 0, y: 0, w: 10, h: 10, cursor: Qt.SizeFDiagCursor },
        { edge: Qt.TopEdge | Qt.RightEdge,   x: sourceWindow.width - 10, y: 0, w: 10, h: 10, cursor: Qt.SizeBDiagCursor },
        { edge: Qt.BottomEdge | Qt.LeftEdge, x: 0, y: sourceWindow.height - 10, w: 10, h: 10, cursor: Qt.SizeBDiagCursor },
        { edge: Qt.BottomEdge | Qt.RightEdge, x: sourceWindow.width - 10, y: sourceWindow.height - 10, w: 10, h: 10, cursor: Qt.SizeFDiagCursor }
    ]

    delegate: MouseArea
    {
        x: modelData.x
        y: modelData.y
        z: 100
        width: modelData.w
        height: modelData.h
        cursorShape: modelData.cursor
        onPressed: sourceWindow.startSystemResize(modelData.edge)
    }
}
