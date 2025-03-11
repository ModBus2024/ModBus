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
            bottom: parent.bottom
            right: parent.right

            // topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
            // leftMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.LEFT_PADDING)
            // bottomMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.BOTTOM_PADDING)
            // rightMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.RIGHT_PADDING)
        }

        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

        Layout.fillHeight: true

        // Enable Right-to-Left layout
        layoutDirection: Qt.RightToLeft

        // Close Button
        ModBusButton
        {
            id: buttonCloseWindowId
            objectName: "buttonCloseWindow"

            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

            anchors
            {
                top: parent.top
                bottom: parent.bottom
                // right: parent.right

                // topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
                // leftMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.LEFT_PADDING)
                // bottomMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.BOTTOM_PADDING)
                // rightMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.RIGHT_PADDING)
            }

            Layout.fillWidth: true
            Layout.fillHeight: true

            // Set default properties
            backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            backgroundColor_Hover: "#D62929"
            bHaveBackground: true
            bHoverEnabled: true
        }

        // Minimize Button
        ModBusButton
        {
            id: buttonMinimizeWindowId
            objectName: "buttonMinimizeWindow"

            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

            Layout.fillWidth: true
            Layout.fillHeight: true

            // Set default properties
            backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            backgroundColor_Hover: "#292929"
            bHaveBackground: true
            bHoverEnabled: true
        }
    }
}
