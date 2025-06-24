import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ModBusButton
{
    id: buttonTCPUpdateTableResultId
    objectName: "buttonTCPUpdateTableResult"

    property string sLabelText: ""
    property string sLabelColor: "transparent"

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
        id: labelTCPUpdateModeTableResultId
        objectName: sLabelText

        // color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
        color: sLabelColor
        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
        font.family: Style.modBusPoppinsFont.name
        text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)
    }

    onTestStateChanged: (_newState) =>
                        {
                            switch(_newState)
                            {
                                case ModBusUIFormatHelper.UPDATEMODE_DEFAULT:
                                {
                                    sLabelText = "labelTCPStartTableResult"
                                    // labelTCPUpdateModeTableResultId.text = "Start"
                                    // labelTCPUpdateModeTableResultId.color = "#005642"
                                    sLabelColor = "#005642"
                                    break
                                }

                                case ModBusUIFormatHelper.UPDATEMODE_STARTED:
                                {
                                    sLabelText = "labelTCPStopTableResult"
                                    // labelTCPUpdateModeTableResultId.text = "Stop"
                                    // labelTCPUpdateModeTableResultId.color = "#A14040"
                                    sLabelColor = "#A14040"
                                    break
                                }

                                case ModBusUIFormatHelper.UPDATEMODE_DISABLED:
                                {
                                    sLabelText = "labelTCPStartTableResult"
                                    // labelTCPUpdateModeTableResultId.text = "Start"
                                    // labelTCPUpdateModeTableResultId.color = "#888"
                                    sLabelColor = "#888"
                                    break
                                }

                                default:
                                break
                            }
                        }

    // Override
    function handleClicked(_bIsEntered: Boolean)
    {
        if (currentState != ModBusUIFormatHelper.UPDATEMODE_DEFAULT)
        {
            console.log("Clicked on button: %d", currentState);
            var state = (currentState == ModBusUIFormatHelper.UPDATEMODE_DEFAULT) ? ModBusUIFormatHelper.UPDATEMODE_STARTED : ModBusUIFormatHelper.UPDATEMODE_DISABLED;
            updateState(state);
        }
    }
}
