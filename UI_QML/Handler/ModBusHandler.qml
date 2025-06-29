import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

/* This is base Handler in ModBusApplication FrontEnd */
Item
{
    id: root

    // Current State Index
    property var currentState: null
    // Current Target Component that controled by ModeHandler
    property var targetComponent: null
    // List of State
    property var listState: []

    /* Base function, these should be override in derived component */
    function onInit()
    {
        console.log("Init Handler: Base!");
    }
}
