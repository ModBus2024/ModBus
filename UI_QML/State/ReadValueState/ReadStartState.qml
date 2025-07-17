import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ReadBaseState
{
    id: root
    stateIndex: ModBusUIFormatHelper.UPDATE_STATE_STARTED

    function onInitState()
    {
        console.log("Init State: ReadStartState")
        if (targetComponent === null)
        {
            console.log("TargetComponent is NULL! Return!")
            return
        }

        // Init
        targetComponent.getButtonLabel().text = "Stop"
        targetComponent.getButtonLabel().color = "#A14040"
    }

    function isAvailableToChange()
    {
        return false
    }

    // Function do main behavior of State when component be clicked
    function handleClicked()
    {
        console.log("Handle Clicked on State: ReadStartState")
        /* Request Service Stop update data periodically */
        var nextState = ModBusUIFormatHelper.UPDATE_STATE_CONNECTED_PERIOD
        console.log("CallBack called: Change state from ", stateIndex, " to ", nextState)
        callBackPtr(nextState)
    }

    // Connected & Disconnected notify
    function onConnectStatusChange()
    {
        console.log("Connected Status Changed received in ReadStartState!");
        var nextState = ModBusUIFormatHelper.UPDATE_STATE_DISABLED_PERIOD
        console.log("CallBack called: Change state from ", stateIndex, " to ", nextState)
        callBackPtr(nextState)
    }

    // Read Mode change notify
    function onReadModeChange()
    {
        console.log("Read Mode changed received on ReadStartState!");
        // vu.chu: Cannot Change Read Mode while reading value
        console.log("Cannot Change ReadMode while reading value from device!!")
    }
}
