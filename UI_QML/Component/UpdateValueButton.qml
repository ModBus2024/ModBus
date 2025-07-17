import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

import "../Handler"

ModBusButton
{
    id: root

    property string sLabelObjectName: ""
    property string sDefaultLabelContext: "Update"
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

    ModBusReadModeHandler
    {
        id: modBusReadModeHandlerId
        targetComponent: root
    }

    // Override
    function handleClicked()
    {
        console.log("Clicked on button: ", root.objectName);
        // Called HandleClicked through ReadModeHandler
        modBusReadModeHandlerId.handleClicked()
    }

    // Handle ReadModeChange notify
    function handleReadModeChanged(_mode : int)
    {
        console.log("Read Mode Changed received in UpdateValueButton! Change to mode ", _mode)
        modBusReadModeHandlerId.onReadModeChanged(_mode)
    }

    function getButtonLabel()
    {
        return labelTCPUpdateModeTableResultId
    }

    // API get State Changing available Status
    function checkStateChangingStatus()
    {
        return modBusReadModeHandlerId.currentState.isAvailableToChange()
    }
}
