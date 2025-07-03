import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ReadBaseState
{
    id: root
    stateIndex: ModBusUIFormatHelper.UPDATE_STATE_CONNECTED_PERIOD

    function onInitState()
    {
        console.log("Init State: ReadConnectedPeriodState")
        if (targetComponent === null)
        {
            console.log("TargetComponent is NULL! Return!")
            return
        }

        // Init
        var tarGetLabel = targetComponent.getButtonLabel()
        tarGetLabel.text = "Start"
        tarGetLabel.color = "#005642"
        targetComponent.bClickEnabled = true
        targetComponent.color = Style.fontColor
    }

    // Function do main behavior of State when component be clicked
    function handleClicked()
    {
        console.log("Handle Clicked on State: ReadConnectedPeriodState")
        /* Request Service update data periodically */
        // Request Handler change state to UPDATE_STATE_STARTED
        var nextState = ModBusUIFormatHelper.UPDATE_STATE_STARTED
        console.log("CallBack called: Change state from ", stateIndex, " to ", nextState)
        callBackPtr(nextState)
    }

    // Connected & Disconnected notify
    function onConnectStatusChange()
    {
        console.log("Connected Status Changed received in ReadConnectedPeriodState!");
        var nextState = ModBusUIFormatHelper.UPDATE_STATE_DISABLED_PERIOD
        console.log("CallBack called: Change state from ", stateIndex, " to ", nextState)
        callBackPtr(nextState)
    }

    // Read Mode change notify
    function onReadModeChange()
    {
        console.log("Read Mode changed received on ReadConnectedPeriodState!");
        var nextState = ModBusUIFormatHelper.UPDATE_STATE_CONNECTED
        console.log("CallBack called: Change state from ", stateIndex, " to ", nextState)
        callBackPtr(nextState)
    }
}
