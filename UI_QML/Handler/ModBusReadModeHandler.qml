import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0
import "../State/ReadValueState"

/* This is base READ MODE Handler in ModBusApplication FrontEnd */
ModBusHandler
{
    id: root
    objectName: "ModBusReadModeHandler"
    property int currentReadMode: -1
    property int checkMask: parseInt("11111", 2) // Present as 5 States
    property int stateMask: 0 // BitMask check State initalize

    /* Declare All Posible States using in ReadModeHandler here */
    ReadConnectedState
    {
        id: readConnectedStateId
        handler: root
        targetComponent: root.targetComponent
        callBackPtr: changeState
    }
    ReadConnectedPeriodState
    {
        id: readConnectedPeriodState
        handler: root
        targetComponent: root.targetComponent
        callBackPtr: changeState
    }
    ReadDisconnectedState
    {
        id: readDisconnectedStateId
        handler: root
        targetComponent: root.targetComponent
        callBackPtr: changeState
    }
    ReadDisconnectedPeriodState
    {
        id: readDisconnectedPeriodStateId
        handler: root
        targetComponent: root.targetComponent
        callBackPtr: changeState
    }
    ReadStartState
    {
        id: readStartStateId
        handler: root
        targetComponent: root.targetComponent
        callBackPtr: changeState
    }
    /*----------------------------------------------------------------*/

    /* Base function, these should be override in derived component */
    function onInit()
    {
        console.log("Init ReadModeHandler!");
        var defaultState = ModBusUIFormatHelper.UPDATE_STATE_DISABLED
        /* vu.chu: Enable below comment line to test default readmode in while ModBus was connected*/
//        var defaultState = ModBusUIFormatHelper.UPDATE_STATE_CONNECTED
        var defaultReadMode = ModBusUIFormatHelper.READMODE_MANUALLY
        console.log("Default ReadMode is ", defaultReadMode)
        currentReadMode = defaultReadMode
        console.log("Default State is ", defaultState)
        changeState(defaultState)
    }

    function changeState(_newStateIdx:int)
    {
        if (currentState !== listState[_newStateIdx])
        {
            if(currentState !== null) console.log("Change stateIndex from ", currentState.stateIndex, " to: ", _newStateIdx)
            // Update new State
            currentState = listState[_newStateIdx];
            // Init new State
            currentState.onInitState()
        }
    }

    // Function do main behavior of State when component be clicked
    function handleClicked()
    {
        console.log("Handle Clicked on: ", root.objectName)
        /* Request Service update data */
        currentState.handleClicked()
    }

    // Connected & Disconnected notify
    function onConnectStatusChange()
    {
        console.log("Connected Status Changed received in: ", root.objectName);
        currentState.onConnectStatusChange()
    }

    // Read Mode Changed notify
    function onReadModeChanged(_mode:int)
    {
        console.log("Read mode Changed received in: ", root.objectName);
        currentReadMode = _mode
        // Emit read-mode changed
        currentState.onReadModeChange()
    }
}
