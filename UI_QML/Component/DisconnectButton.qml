import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ModBusButton
{
    id: buttonDisconnectId
    objectName: "buttonDisconnect"

    bHaveBackground: false
    bHoverEnabled: true
    mouseAreaZ: 100

    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
    color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
    anchors.bottom: parent.bottom
    radius: 20

    Rectangle
    {
        id: contentButtonContainerRectId
        objectName: "contentButtonContainerRect"

        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
        color: "transparent"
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
            id: contentButtonRowLayoutId
            objectName: "contentButtonRowLayout"

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter

            // Icon
            ModBusIcon
            {
                id: wifiIconId
                objectName: "iconTCPWifi"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                Layout.alignment: Qt.AlignVCenter

                // Set default properties
                sIconSource: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            }

            // Label Disconnect
            ModBusLabel
            {
                id: labelDisconnectId
                objectName: "labelTCPDisconnect"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                font.family: Style.modBusPoppinsFont.name
                text: "Disconnect"
            }
        }
    }

    onTestStateChanged: (_newState) =>
                        {
                            switch(_newState)
                            {
                                case ModBusUIFormatHelper.DEFAULT:
                                {
                                    backgroundColor_Default = "#A14040"
                                    break
                                }

                                case ModBusUIFormatHelper.HOVER:
                                {
                                    backgroundColor_Hover = "#CE7575"
                                    break
                                }

                                case ModBusUIFormatHelper.PRESSED:
                                {
                                    bIsVisible = false
                                    updateState(ModBusUIFormatHelper.LOADING)
                                    break
                                }

                                case ModBusUIFormatHelper.LOADING:
                                {
                                    break
                                }

                                case ModBusUIFormatHelper.DISABLE:
                                {
                                    break
                                }

                                default:
                                break
                            }
                        }
}
