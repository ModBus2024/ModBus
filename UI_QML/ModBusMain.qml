import QtQuick 2.15
import QtQuick.Controls 2.9
import ModBus.FormatHelper 1.0

Window
{
    id: connectMethodScene
    objectName: "connectMethodScene"
    width: parseFloat(FormatHelper.getValue("connectMethodScene", ModBusUIFormatHelper.Width))
    height: parseFloat(FormatHelper.getValue("connectMethodScene", ModBusUIFormatHelper.Height))
    visible: true
    title: qsTr("ModBus")

    Image
    {
        id: backgroundImageId
        anchors.fill: parent
        source: FormatHelper.getValue("connectMethodScene", ModBusUIFormatHelper.Source)
    }

    Rectangle {
        id: buttonConnectTCP
        objectName: "buttonConnectTCP"
        width: parseFloat(FormatHelper.getValue("buttonConnectTCP", ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getValue("buttonConnectTCP", ModBusUIFormatHelper.Height))
        anchors.centerIn: parent
        property bool isHovered: false
        color: "transparent"
        Image {
            id: backgroundButtonImageId
            anchors.fill: parent
            source: FormatHelper.getValue("buttonConnectTCP", ModBusUIFormatHelper.Source)
        }
        MouseArea
        {
            anchors.fill: parent
            hoverEnabled: true
            onEntered: backgroundButtonImageId.source = FormatHelper.getValue(parent.objectName, ModBusUIFormatHelper.Source, ModBusUIFormatHelper.HOVER)
            onExited:backgroundButtonImageId.source = FormatHelper.getValue(parent.objectName, ModBusUIFormatHelper.Source)
        }

        Component.onCompleted: console.log(ModBusUIFormatHelper.Width)
    }
}
