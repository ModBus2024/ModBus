import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0
import "./List/ListView"

Rectangle
{
    id: root

    property string sIconConnectMethod: ""
    property string sConnectMethodText: ""

    anchors
    {
        left: parent.left
        bottom: parent.bottom
    }
    color: "transparent"

    Rectangle
    {
        id: titleTCPWindowLeftPanelRectId
        objectName: "titleTCPWindowLeftPanelRect"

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
        color: "transparent"

        RowLayout
        {
            id: titleTCPWindowLeftPanelRowLayoutId
            objectName: "titleTCPWindowLeftPanelRowLayout"

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

            // Icon
            ModBusIcon
            {
                id: iconConnectMethodId
                objectName: sIconConnectMethod

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                color: "#02C78C"

                Layout.alignment: Qt.AlignVCenter

                // Set default properties
                sIconSource: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            }

            // Label connect method
            ModBusLabel
            {
                id: labelConnectMethodId
                objectName: "labelConnectMethod"

                // width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                // height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                font.family: Style.modBusPoppinsFont.name
                text: sConnectMethodText
            }

            // Label Connect
            ModBusLabel
            {
                id: labelConnectWindowLeftPanelId
                objectName: "labelConnectWindowLeftPanel"

                // width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                // height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                font.family: Style.modBusPoppinsFont.name
                text: "Connect"
            }
        }
    }

    // DeviceList
    // {

    // }
}
