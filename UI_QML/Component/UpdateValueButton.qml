import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ModBusButton
{
    id: root

    property string sLabelObjectName: ""
    bHaveBackground: false
    mouseAreaZ: 100

    ModBusLabel
    {
        id: labelTCPUpdateModeTableResultId
        objectName: sLabelObjectName
        anchors.centerIn: parent

        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
        font.family: Style.modBusPoppinsFont.name
        text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)
    }

    onTestStateChanged: (_newState) =>
    {
                            console.log(root.objectName, ":: onTestStateChanged: Changed to state (", _newState, ")")
                            switch(_newState)
                            {
                                case ModBusUIFormatHelper.PERIOD_UPDATE_STATE_DEFAULT:
                                {
                                    labelTCPUpdateModeTableResultId.text = "Start"
                                    labelTCPUpdateModeTableResultId.color = "#005642"
                                    bClickEnabled = true
                                    break
                                }
                                case ModBusUIFormatHelper.PERIOD_UPDATE_STATE_STARTED:
                                {
                                    labelTCPUpdateModeTableResultId.text = "Stop"
                                    labelTCPUpdateModeTableResultId.color = "#A14040"
                                    break
                                }
                                case ModBusUIFormatHelper.PERIOD_UPDATE_STATE_DISABLED:
                                {
                                    labelTCPUpdateModeTableResultId.text = "Start"
                                    labelTCPUpdateModeTableResultId.color = "#D1D1D1"
                                    bClickEnabled = false;
                                    break
                                }
                                default:
                                {
                                    console.log(root.objectName, ":: onTestStateChanged: Changed to UNKNOWN state (", _newState, ") --> Skipped!!")
                                    break;
                                }
        }
    }

    // Override
    function handleClicked()
    {
        console.log("Clicked on button: ", root.objectName);
        var state = (currentState === ModBusUIFormatHelper.PERIOD_UPDATE_STATE_DEFAULT) ? ModBusUIFormatHelper.PERIOD_UPDATE_STATE_STARTED : ModBusUIFormatHelper.PERIOD_UPDATE_STATE_DEFAULT;
        updateState(state);
    }
}
