import QtQuick 2.15
import "../../ModBusLabel.qml"

ModBusDelegate
{
    id: root

    property string sDeviceText: ""

    anchors.fill: parent
    color: "#005642"

    ModBusLabel
    {
        id: labelDeviceId
        objectname: "labelDevice"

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
        font.pixelSize: parseFloat(FormatHelper.getProperty(objectname, ModBusUIFormatHelper.FontSize))
        font.weight: parseFloat(FormatHelper.getProperty(objectname, ModBusUIFormatHelper.FontWeight))
        font.family: FormatHelper.getProperty(objectname, ModBusUIFormatHelper.FontFamily)
        text: sDeviceText
    }

    // Override
    function handleFunction() {}
}
