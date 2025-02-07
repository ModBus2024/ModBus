import QtQuick 2.15
import QtQuick.Controls 2.9

Page
{
    padding: 0
    background: Rectangle
    {
        anchors.fill: parent
        color: "#F6F6F6"
    }

    property var gModBusStack: StackView.view
}
