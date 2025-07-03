import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ReadBaseState
{
    id: root
    stateIndex: ModBusUIFormatHelper.UPDATE_STATE_DISABLED_PERIOD

    function onInitState()
    {
        console.log("Init State: ReadDisConnectedPeriodState")
        if (targetComponent === null)
        {
            console.log("TargetComponent is NULL! Return!")
            return
        }

        // Init
        var tarGetLabel = targetComponent.getButtonLabel()
        tarGetLabel.text = "Start"
        tarGetLabel.color = "#D1D1D1"
        targetComponent.bClickEnabled = false
        targetComponent.color = Style.fontColor
    }

    // Connected & Disconnected notify
    function onConnectStatusChange()
    {
        console.log("Connected Status Changed received in ReadDisConnectedPeriodState!");
        console.log("CallBack called: Change state from ", stateIndex, " to ", handler.prevStateIndex)
        callBackPtr(handler.prevStateIndex)
    }

    // Read Mode change notify
    function onReadModeChange()
    {
        console.log("Read Mode changed received on ReadDisconnectedState!");
        var nextState = ModBusUIFormatHelper.UPDATE_STATE_DISABLED
        console.log("CallBack called: Change state from ", stateIndex, " to ", nextState)
        callBackPtr(nextState)
    }
}
