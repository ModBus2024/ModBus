import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ReadBaseState
{
    id: root
    stateIndex: ModBusUIFormatHelper.UPDATE_STATE_CONNECTED

    function onInitState()
    {
        console.log("Init State: ReadConnectedState")
        if (targetComponent === null)
        {
            console.log("TargetComponent is NULL! Return!")
            return
        }

        // Init
        var tarGetLabel = targetComponent.getButtonLabel()
        tarGetLabel.text = "Update"
        tarGetLabel.color = "#005642"
        targetComponent.bClickEnabled = true
        targetComponent.color = Style.background_mainScreen
    }

    // Function do main behavior of State when component be clicked
    function handleClicked()
    {
        console.log("Handle Clicked on State: ReadConnectedState")
        /* Request Service update data */
    }

    // Connected & Disconnected notify
    function onConnectStatusChange()
    {
        console.log("Connecte Status Changed received in ReadConnectedState!");
        var nextState = ModBusUIFormatHelper.UPDATE_STATE_DISABLED
        console.log("CallBack called: Change state from ", stateIndex, " to ", nextState)
        callBackPtr(nextState)
    }

    // Read Mode change notify
    function onReadModeChange()
    {
        console.log("Read Mode changed received on ReadConnectedState!");
        var nextState = ModBusUIFormatHelper.UPDATE_STATE_CONNECTED_PERIOD
        console.log("CallBack called: Change state from ", stateIndex, " to ", nextState)
        callBackPtr(nextState)
    }
}
