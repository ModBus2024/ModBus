import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

Rectangle
{
    id: root
    // objectName: "textFieldContainerRect"

    property string sColorBackground: "transparent"

    // width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
    // height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
    color: sColorBackground
    radius: 4
    border
    {
        color: "#888888"
        width: 0.5
        pixelAligned: true
    }

    Rectangle
    {
        id: textFieldUpdateModeContainerRectId
        objectName: "textFieldUpdateModeContainerRect"

        // width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
        // height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

        color: "blue"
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

        RowLayout
        {
            id: textFieldUpdateModeRowLayoutId
            objectName: "textFieldUpdateModeRowLayout"

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
            anchors.fill: parent
            // Rectangle
            // {
            //     // width: Layout.width
            //     height: Layout.height
            //     width: 166
            //     // height: 24
            //     color: "green"
            // }

            ModBusTextField
            {
                width: 166
                // height: 24
                Layout.fillHeight: true
                // Layout.fillWidth: true

                numberTest: 500
            }

            UpdateValueButton
            {
                width: 38
                // height: 24

                Layout.fillHeight: true
                // Layout.fillWidth: true
                sLabelText: "labelTCPStartTableResult"
                color: "red"
            }
        }
    }
}
