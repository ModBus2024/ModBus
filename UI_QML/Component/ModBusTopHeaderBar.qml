import QtQuick 2.15
import Style 1.0

Rectangle
{
    id: root
    visible: true
    color: Style.background_bar
    property var refWindow: NULL

    MouseArea
    {
        anchors.fill: parent
        onPressed:
        {
            refWindow.startSystemMove()
            // refWindow.startSystemResize(Qt.BottomEdge | Qt.RightEdge)
        }
    }
}
