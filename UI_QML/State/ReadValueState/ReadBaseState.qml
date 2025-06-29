import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0
import "../"

ModBusState
{
    id: root

    /* Virtual Function, override in derived component if needed */
    // Inititalize
    function onInitState()
    {
        console.log("Init State: ReadBaseState")
    }

    // Function to check dynamically change state process is available or not
    function isAvailableToChange()
    {
        return true
    }

    // Function do main behavior of State when component be triggered (Clicked, hovered, ...)
    function handleClicked()
    {
        console.log("Handle Clicked on State: ReadBaseState")
    }

    // Connected & Disconnected notify
    function onConnectStatusChange()
    {
        console.log("Connected Status Changed received in ReadBaseState!");
    }

    // Read Mode change notify
    function onReadModeChange()
    {
        console.log("Read Mode changed received on ReadBaseState!");
    }

    // Component complete load process notify
    Component.onCompleted:
    {
        if (handler == null)
        {
            console.log("Handler is NULL! Return!")
            return
        }

        // Register State itself into handler's List of State
        handler.listState[stateIndex] = this
        // Update StateMask
        handler.stateMask |= (1 << stateIndex)

        // Check if all States was create completedly --> Call InitHandler
        if (handler.stateMask === handler.checkMask)
        {
            console.log("All States was created completedly! Call Handler's Initialization")
            handler.onInit()
        }
    }
}
