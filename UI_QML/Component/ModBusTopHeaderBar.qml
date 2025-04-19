import QtQuick 2.15
import Style 1.0

Rectangle
{
    id: root

    property var sourceWindow: NULL

    visible: true
    color: Style.background_bar

    MouseArea
    {
        anchors.fill: parent
        onPressed:
        {
            sourceWindow.startSystemMove()
        }
    }
}
