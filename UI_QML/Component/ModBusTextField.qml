import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

Rectangle
{
    id: root
    objectName: "textFieldRect"

    property int numberTest: 0

    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

    visible: true
    color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
    radius: 4
    border
    {
        color: "#888888"
        width: 0.5
        pixelAligned: true
    }

    TextField
    {
        id: textFieldId
        objectName: "textField"

        placeholderText: numberTest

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

        background: Rectangle
        {
            color: "transparent"
            border.width: 0
        }

        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
        font.family: Style.modBusPoppinsFont.name
        font.styleName: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontStyle)

        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}
