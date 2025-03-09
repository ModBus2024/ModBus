import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ModBusTopHeaderBar
{
    id: root
    property bool bIsHovered: false

    RowLayout
    {
        id: topHeaderBarButtonRowLayoutId
        objectName: "topHeaderBarButtonRowLayout"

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

        // Minimize Button
        ModBusButton
        {
            id: buttonMinimizeWindowId
            objectName: "buttonMinimizeWindow"

            color: bIsHovered ? "#292929" : "transparent"

            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

            anchors
            {
                top: parent.top
                left: parent.left
                bottom: parent.bottom

                topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
                leftMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.LEFT_PADDING)
                bottomMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.BOTTOM_PADDING)
                rightMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.RIGHT_PADDING)
            }

            // Set default properties
            backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            bHaveBackground: true
            bHoverEnabled: true
        }
    }
}
