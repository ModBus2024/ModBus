import QtQuick 2.15
import Style 1.0

Rectangle
{
    id: root
    visible: true
    color: Style.background_bar
    property var sourceWindow: NULL

    MouseArea
    {
        anchors.fill: parent
        onPressed:
        {
            sourceWindow.startSystemMove()
        }
    }
}
