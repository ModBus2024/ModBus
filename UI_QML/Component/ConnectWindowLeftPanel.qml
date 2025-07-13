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
        id: titleConnectWindowLeftPanelRectId
        objectName: "titleConnectWindowLeftPanelRect"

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
            id: titleConnectWindowLeftPanelRowLayoutId
            objectName: "titleConnectWindowLeftPanelRowLayout"

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

            // Icon
            ModBusIcon
            {
                id: iconConnectMethodId
                objectName: sIconConnectMethod

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                // color: "#02C78C"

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

                // color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                font.family: Style.modBusPoppinsFont.name
                // text: sConnectMethodText
                text: "<font color='#02C78C'>" + sConnectMethodText + "</font> <font color='#FFF'>Connect</font>"
            }
        }
    }

    DeviceList
    {
        id: deviceListId

        implicitWidth: 166
        implicitHeight: 415
        anchors
        {
            top: parent.top
            left: parent.left
            // bottom: parent.bottom
            // right: parent.right

            topMargin: 56
            leftMargin: 0
            // bottomMargin: 96
            // rightMargin: 34
        }
    }

    Rectangle
    {
        id: buttonAddDelDevicWindowLeftPanelRectId
        objectName: "buttonAddDelDevicWindowLeftPanelRect"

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
            id: buttonAddDelDevicWindowLeftPanelRowLayoutId
            objectName: "buttonAddDelDevicWindowLeftPanelRowLayout"

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

            // Add Device Button
            Rectangle
            {
                id: buttonAddDeviceRectId
                objectName: "buttonAddDeviceRect"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                radius: 20
                border
                {
                    color: "#D1D1D1"
                    width: 0.5
                    pixelAligned: true
                }
                color: "transparent"
                ModBusButton
                {
                    id: buttonAddDeviceId
                    objectName: "buttonAddDevice"

                    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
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
                    // Layout.fillWidth: true
                    // Layout.fillHeight: true

                    // Set default properties
                    backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
                    // backgroundColor_Hover: "#02C78C"
                    bHaveBackground: true
                    bHoverEnabled: true

                    function handleHovered(_bIsEntered)
                    {
                        console.log("Hovered on buton: Call button AddDevice handling method...")
                        console.log("Hovered on buton: Visible: %d", _bIsEntered)
                        // Changed shadow box visible status
                        parent.color = _bIsEntered ? "#02C78C" : "transparent"
                    }

                    function handleClicked()
                    {
                        console.log("Clicked on button: ", objectName);
                    }
                }
            }

            // Delete Device Button
            Rectangle
            {
                id: buttonDelDeviceRectId
                objectName: "buttonDelDeviceRect"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                radius: 20
                border
                {
                    color: "#D1D1D1"
                    width: 0.5
                    pixelAligned: true
                }
                color: "transparent"
                ModBusButton
                {
                    id: buttonDelDeviceId
                    objectName: "buttonDelDevice"

                    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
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
                    // Layout.fillWidth: true
                    // Layout.fillHeight: true

                    // Set default properties
                    backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
                    // backgroundColor_Hover: "#A14040"
                    bHaveBackground: true
                    bHoverEnabled: true

                    function handleHovered(_bIsEntered)
                    {
                        console.log("Hovered on buton: Call button DelDevice handling method...")
                        console.log("Hovered on buton: Visible: %d", _bIsEntered)
                        // Changed shadow box visible status
                        parent.color = _bIsEntered ? "#A14040" : "transparent"
                    }

                    function handleClicked()
                    {
                        console.log("Clicked on button: ", objectName);
                    }
                }
            }
        }
    }
}
