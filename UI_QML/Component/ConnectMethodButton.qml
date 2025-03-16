import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import Qt5Compat.GraphicalEffects
import ModBus.FormatHelper 1.0

/*
    Component: ConnectMethodButton
    Background Image: LinearGradient with 42 degree
    Clicked: true
    Hovered: true
    onHovered: Shadow box visible
*/
ModBusButton
{
    id: root
    property bool bIsVisibleShadow: false

    property string sMethodText: ""
    property string sIconName: ""

    property string sMainMethodLabel: "labelMainMethod"

    // ConnectMethod button's  Background
    Rectangle
    {
        id: backgroundRectId
        visible: false
        anchors.fill: parent
        color: "transparent"
        clip: true

        /* 
            Shadow Effect: Angle 42 degrees
            Figma property:
                + Default: background: linear-gradient(42deg, rgba(255, 255, 255, 0.05) 30.24%, rgba(255, 255, 255, 0.15) 45.99%, rgba(255, 255, 255, 0.05) 60.44%);
                + Hovered: background: linear-gradient(42deg, rgba(255, 255, 255, 0.10) 30.24%, rgba(255, 255, 255, 0.25) 45.99%, rgba(255, 255, 255, 0.10) 60.44%);
        */
        LinearGradient
        {
            id: linearGradientEffectId
            anchors.fill: parent
            start: Qt.point(parent.width * 0.7, 0)
            end: Qt.point(parent.width * 0.3, parent.height)
            gradient: Gradient {
                GradientStop { position: 0.3024; color: bIsVisibleShadow ? Qt.rgba(1, 1, 1, 0.2) : Qt.rgba(1, 1, 1, 0.05) }
                GradientStop { position: 0.4599; color: bIsVisibleShadow ? Qt.rgba(1, 1, 1, 0.35) : Qt.rgba(1, 1, 1, 0.15) }
                GradientStop { position: 0.6044; color: bIsVisibleShadow ? Qt.rgba(1, 1, 1, 0.2) : Qt.rgba(1, 1, 1, 0.05) }
            }
        }
        
        RowLayout
        {
            id: buttonConnectMethodRowLayout
            objectName: "buttonConnectMethodRowLayout"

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

            // XXX Connect Labels
            ColumnLayout
            {
                id: labelConnectColumnLayout
                objectName: "labelConnectColumnLayout"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.alignment: Qt.AlignVCenter

                spacing: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing)

                // Label Method
                ModBusLabel
                {
                    id: mainMethodLabelId

                    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                    color: FormatHelper.getProperty(sMainMethodLabel, ModBusUIFormatHelper.Color)
                    font.pixelSize: parseFloat(FormatHelper.getProperty(sMainMethodLabel, ModBusUIFormatHelper.FontSize))
                    font.weight: parseFloat(FormatHelper.getProperty(sMainMethodLabel, ModBusUIFormatHelper.FontWeight))
                    font.family: FormatHelper.getProperty(sMainMethodLabel, ModBusUIFormatHelper.FontFamily)
                    text: sMethodText
                }
                
                // Label Connect
                ModBusLabel
                {
                    id: labelConnect
                    objectName: "labelConnect"

                    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                    color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                    font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                    font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                    font.family: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontFamily)
                    text: "CONNECT"
                }
            }

            // Icon
            ModBusIcon
            {
                id: mainMethodIconId
                objectName: sIconName

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                //Layout.fillHeight: true
                Layout.alignment: Qt.AlignVCenter

                // Set default properties
                sIconSource: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            }
        }

        // Expand Button
        ModBusButton
        {
            id: iconButtonOpenNewWindowId
            objectName: "iconOpenNewWindow"

            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

            anchors
            {
                top: parent.top
                right: parent.right

                topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
                rightMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.RIGHT_PADDING)
            }

            // Set default properties
            backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            bHaveBackground: true
        }
    }

    // Capture the origin background Rectangle in a 12 pixel radius mask
    OpacityMask
    {
        id: backgroundOpacityMaskId
        anchors.fill: backgroundRectId
        source: backgroundRectId
        maskSource: Rectangle {
            width: backgroundRectId.width
            height: backgroundRectId.height
            radius: 12
        }
    }

    function handleHovered(_bIsEntered)
    {
        console.log("Hovered on buton: Call ConnectMethodButton handling method...")
        console.log("Hovered on buton: Visible: %d", _bIsEntered)
        // Changed shadow box visible status 
        bIsVisibleShadow = _bIsEntered
    }
}
