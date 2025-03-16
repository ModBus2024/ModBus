import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Qt5Compat.GraphicalEffects

import "../Component"

BaseScene
{
    id: root
    objectName: "connectMethodScene"

    property real nRadius: 20

    Rectangle
    {
        anchors.fill: parent
        color: "#121212"
    }

    Item
    {
        anchors.fill: parent

        Image
        {
            id: backgroundImageId
            visible: false
            anchors.fill: parent
            source: FormatHelper.getProperty(root.objectName, ModBusUIFormatHelper.Source)
        }

        OpacityMask
        {
            id: backgroundOpacityMaskId

            width: backgroundImageId.width + root.nRadius
            height: backgroundImageId.height + root.nRadius
            source: backgroundImageId
            maskSource: Rectangle
            {
                width: backgroundImageId.width + root.nRadius
                height: backgroundImageId.height + root.nRadius
                radius: root.nRadius
            }
        }
    }

    // Set column layout for 2 connect method button
    ColumnLayout
    {
        id: connectMethodSceneColumnLayoutId
        objectName: "connectMethodSceneColumnLayout"

        anchors
        {
            top: parent.top
            left: parent.left
            bottom: parent.bottom
            right: parent.right

            topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
            leftMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.LEFT_PADDING)
            bottomMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.BOTTOM_PADDING)
            rightMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.RIGHT_PADDING)
        }

        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

        // Child Components
        ModBusLabel
        {
            id: labelChooseConnectingMethod
            objectName: "labelChooseConnectingMethod"

            color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
            font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
            font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
            font.family: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontFamily)
            text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)

            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

            Layout.fillHeight: true
        }

        ConnectMethodButton
        {
            id: buttonConnectTCPId
            objectName: "buttonConnectTCP"

            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

            // Set default properties
            bHoverEnabled: true
            sMethodText: "TCP"
            sIconName: "iconWifi"

            Layout.fillWidth: true
            Layout.fillHeight: true
        }

        ConnectMethodButton
        {
            id: buttonConnectSerialId
            objectName: "buttonConnectSerial"
            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

            // Set Default properties
            bHoverEnabled: true
            sMethodText: "SERIAL"
            sIconName: "iconSerial"

            Layout.fillWidth: true
            Layout.fillHeight: true
        }
    }
}
