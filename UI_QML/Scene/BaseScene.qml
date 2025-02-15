import QtQuick 2.15
import QtQuick.Controls 2.9
import Style 1.0

Page
{
    padding: 0
    anchors
    {
        right: parent.right
        bottom: parent.bottom
    }
    background: Rectangle
    {
        anchors.fill: parent
        color: Style.background_mainScreen
        radius: 20
    }

    property var gModBusStack: StackView.view
}
