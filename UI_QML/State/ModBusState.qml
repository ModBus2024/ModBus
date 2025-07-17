import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

Item
{
    id: root
    property var targetComponent: null
    property var callBackPtr: null
    property var handler: null
    property int stateIndex: -1

    /* Virtual Function, override in derived component if needed */
    // Inititalize
    function onInitState()
    {
        console.log("Init State: Base")
    }

    // Function do main behavior of State when component be triggered (Clicked, hovered, ...)
    function handleClicked()
    {
        console.log("Handle Clicked on State: Base")
    }
}
