import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.5
import ModBus.FormatHelper 1.0
import Style 1.0

/*
* This is base component for all delegate used in ModBus Application
* All Delegate should expand ModBusDelegateBase.qml
*/
Rectangle
{
    id: root
    // Parent List/Table used this delegate
    property var parentFlickable: null
    // Delegate's index in flickable
    property int nIndex: 0

    /* Base Methods */
    // Function Initialize
    function onInit()
    {
        console.log("Initialization Called on ModBusDelegateBase!")
    }

    // Function Finalize
    function onFinalize()
    {
        console.log("Finalization Called on ModBusDelegateBase!")
    }

    // Function handle clicked
    function handleClicked()
    {
        console.log("Handle clicked received on ModBusDelegateBase!")
    }

    // Function handle hovered
    function handleHovered()
    {
        console.log("Handle hovered received on ModBusDelegateBase!")
    }
}
