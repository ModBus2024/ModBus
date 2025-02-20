import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0

import "../Component"

BaseScene
{
    id: root
    objectName: "connectMethodScene"
    anchors.fill: parent

    Image
    {
        id: backgroundImageId
        visible: true
        anchors.fill: parent
        source: FormatHelper.getProperty(root.objectName, ModBusUIFormatHelper.Source)
    }

    // Set column layout for 2 connect method button
    ColumnLayout
    {
        id: connectMethodSceneColumnLayoutId
        objectName: "connectMethodSceneColumnLayout"

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom

        // Set margin or column layout base on scene
        anchors
        {
            topMargin: FormatHelper.getPadding(connectMethodSceneColumnLayoutId.objectName, ModBusUIFormatHelper.TOP_PADDING)
            leftMargin: FormatHelper.getPadding(connectMethodSceneColumnLayoutId.objectName, ModBusUIFormatHelper.LEFT_PADDING)
            bottomMargin: FormatHelper.getPadding(connectMethodSceneColumnLayoutId.objectName, ModBusUIFormatHelper.BOTTOM_PADDING)
            rightMargin: FormatHelper.getPadding(connectMethodSceneColumnLayoutId.objectName, ModBusUIFormatHelper.RIGHT_PADDING)
        }

        // Set Spacing
        spacing: parseFloat(FormatHelper.getProperty(connectMethodSceneColumnLayoutId.objectName, ModBusUIFormatHelper.Spacing))

        // Child Components
        ModBusButton
        {
            id: buttonConnectTCPId
            objectName: "buttonConnectTCP"
            Layout.fillWidth: true
            Layout.preferredHeight: (parent.height - spacing) / 2
//            width: parseFloat(FormatHelper.getProperty(buttonConnectTCPId.objectName, ModBusUIFormatHelper.Width))
//            height: parseFloat(FormatHelper.getProperty(buttonConnectTCPId.objectName, ModBusUIFormatHelper.Height))

            // Set default properties
            bHaveBackground: true
            bHoverEnabled: true
            backgroundSource_Default: FormatHelper.getProperty(buttonConnectTCPId.objectName, ModBusUIFormatHelper.Source)
            backgroundSource_Hover: FormatHelper.getProperty(buttonConnectTCPId.objectName, ModBusUIFormatHelper.Source, ModBusUIFormatHelper.HOVER)
        }

        ModBusButton
        {
            id: buttonConnectSerialId
            objectName: "buttonConnectSerial"
            Layout.fillWidth: true
            Layout.preferredHeight: (parent.height - spacing) / 2
//            width: parseFloat(FormatHelper.getProperty(buttonConnectSerialId.objectName, ModBusUIFormatHelper.Width))
//            height: parseFloat(FormatHelper.getProperty(buttonConnectSerialId.objectName, ModBusUIFormatHelper.Height))

            // Set Default properties
            bHaveBackground: true
            bHoverEnabled: true
            backgroundSource_Default: FormatHelper.getProperty(buttonConnectSerialId.objectName, ModBusUIFormatHelper.Source)
            backgroundSource_Hover: FormatHelper.getProperty(buttonConnectSerialId.objectName, ModBusUIFormatHelper.Source, ModBusUIFormatHelper.HOVER)
        }
    }
}
