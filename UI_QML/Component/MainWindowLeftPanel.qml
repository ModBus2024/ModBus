import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.5
import ModBus.FormatHelper 1.0
import Style 1.0

ModBusLeftPanel
{
    id: root
    // property string sMethodText: ""

    ModBusLabel
    {
        id: modBusLabelLeftPanelId
        objectName: "labelModbus"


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
        // z: 100
        // width: implicitWidth
        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
//        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
        font.weight: Font.Normal
        font.family: Style.modBusPoppinsFont.name
        wrapMode: Text.Normal
        text: "Modbus"

    }

    // Icon
    ModBusIcon
    {
        id: mainLeftIconPanel
        objectName: "logoIconModbus"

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


        //Layout.fillHeight: true
        Layout.alignment: Qt.AlignVCenter

        // Set default properties
        sIconSource: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
    }

    function changeFontSource(_fontSource: string)
    {
        poppinsFont.name = _fontSource
    }
}
