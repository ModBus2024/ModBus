import QtQuick 2.15
import QtQuick.Controls 2.9
import ModBus.FormatHelper 1.0

BaseScene
{
    id: connectMethodScene
    objectName: "connectMethodScene"
    width: parseFloat(FormatHelper.getValue(objectName, ModBusUIFormatHelper.Width))
    height: parseFloat(FormatHelper.getValue(objectName, ModBusUIFormatHelper.Height))

    Image
    {
        id: backgroundImageId
        anchors.fill: parent
        source: FormatHelper.getValue(objectName, ModBusUIFormatHelper.Source)
    }

    Rectangle
    {
        id: buttonConnectTCP
        objectName: "buttonConnectTCP"
        width: parseFloat(FormatHelper.getValue(objectName, ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getValue(objectName, ModBusUIFormatHelper.Height))
        anchors.centerIn: parent
        property bool isHovered: false
        color: "transparent"
        Image
        {
            anchors.fill: parent
            source: FormatHelper.getValue(buttonConnectTCP.objectName, ModBusUIFormatHelper.Source)
        }
        MouseArea
        {
            anchors.fill: parent
            hoverEnabled: true
            onEntered: backgroundButtonImageId.source = FormatHelper.getValue(parent.objectName, ModBusUIFormatHelper.Source, ModBusUIFormatHelper.HOVER)
            onExited:backgroundButtonImageId.source = FormatHelper.getValue(parent.objectName, ModBusUIFormatHelper.Source)
        }
    }

    Rectangle
    {
        id: buttonConnectSerial
        objectName: "buttonConnectSerial"
        width: parseFloat(FormatHelper.getValue(objectName, ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getValue(objectName, ModBusUIFormatHelper.Height))
        anchors.centerIn: parent
        property bool isHovered: false
        color: "transparent"
        Image
        {
            anchors.fill: parent
            source: FormatHelper.getValue(buttonConnectSerial.objectName, ModBusUIFormatHelper.Source)
        }
        MouseArea
        {
            anchors.fill: parent
            hoverEnabled: true
            onEntered: backgroundButtonImageId.source = FormatHelper.getValue(parent.objectName, ModBusUIFormatHelper.Source, ModBusUIFormatHelper.HOVER)
            onExited:backgroundButtonImageId.source = FormatHelper.getValue(parent.objectName, ModBusUIFormatHelper.Source)
        }
    }
}
