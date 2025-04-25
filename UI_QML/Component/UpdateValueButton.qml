import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ModBusButton
{
    id: buttonTCPUpdateTableResultId
    objectName: "buttonTCPUpdateTableResult"

    property string sLabelText: ""

    bHaveBackground: false
    bHoverEnabled: false
    mouseAreaZ: 100

    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
    color: "transparent"
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.verticalCenter: parent.verticalCenter

    ModBusLabel
    {
        id: labelTCPUpdateTableResultId
        // objectName: "labelTCPUpdateTableResult"
        objectName: sLabelText

        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
        font.family: Style.modBusPoppinsFont.name
        text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)
    }

    onTestStateChanged: (_newState) =>
                        {
                            switch(_newState)
                            {
                                case ModBusUIFormatHelper.CONNECT_DEFAULT:
                                {
                                    backgroundColor_Default = "#005642"
                                    sIconName = "iconTCPWifi"
                                    sLabelText = "labelTCPConnect"
                                    bIsLoadingState = false
                                    break
                                }

                                case ModBusUIFormatHelper.CONNECT_HOVER:
                                {
                                    backgroundColor_Hover = "#02C78C"
                                    sIconName = "iconTCPWifi"
                                    sLabelText = "labelTCPConnect"
                                    bIsLoadingState = false
                                    break
                                }

                                case ModBusUIFormatHelper.LOADING:
                                {
                                    backgroundColor_Default = "#02C78C"
                                    backgroundColor_Hover = "#02C78C"
                                    sIconName = ""
                                    sLabelText = "labelTCPLoading"
                                    bIsLoadingState = true
                                    break
                                }

                                case ModBusUIFormatHelper.DISCONNECT_DEFAULT:
                                {
                                    backgroundColor_Hover = "#A14040"
                                    sIconName = "iconTCPWifi"
                                    sLabelText = "labelTCPDisconnect"
                                    bIsLoadingState = false
                                    break
                                }

                                case ModBusUIFormatHelper.DISCONNECT_HOVER:
                                {
                                    backgroundColor_Hover = "#CE7575"
                                    sIconName = "iconTCPWifi"
                                    sLabelText = "labelTCPDisconnect"
                                    bIsLoadingState = false
                                    break
                                }

                                default:
                                break
                            }
                        }

    //Override methods
    function updateState(_newState)
    {
        if (currentState !== _newState)
        {
            currentState = _newState
            testStateChanged(_newState)
        }
    }
}
