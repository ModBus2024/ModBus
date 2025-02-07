import QtQuick 2.15
import QtQuick.Controls 2.9

import "./Window"

Window
{
    id: mainAppId
    width: 1080
    height: 768
    visible: true
    title: qsTr("ModBus")

    Rectangle
    {
        anchors.fill: parent
        color: "#005642"
    }

    Rectangle {
        width: 768
        height: 252
        anchors.centerIn: parent
        property bool isHovered: false
        color: "transparent"
        Image {
            id: backgroundId
            anchors.fill: parent
            source: "qrc:/Resource/Icon/button-connect-TCP-default.png"
        }
        MouseArea
        {
            anchors.fill: parent
            hoverEnabled: true
            onEntered: backgroundId.source = "qrc:/Resource/Icon/button-connect-TCP-hover.png"
            onExited:backgroundId.source = "qrc:/Resource/Icon/button-connect-TCP-default.png"
        }
    }
}
