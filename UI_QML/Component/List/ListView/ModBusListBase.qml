import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.5
import ModBus.FormatHelper 1.0
import Style 1.0

import "../Delegate"

/*
* This is ModBusList Interface that present as base template for all ListView in ModBus Application
* All another list template should expand ModBusListBase.qml
*/
ListView
{
    id: root
    // Current focus delegate's index
    property int nCurrentIndex: 0
    // ScrollBar used for ListView (null -> No Scroll Bar)
    property var currentScrollBar: null
    // Flick Direction
    property int nFlickableDir: 0

    clip: true

    /* Base Methods */
    // Function initialize ListView
    function onInit()
    {
        console.log("Init Base ListView")
    }

    // Function that handle clicked into delegate at index: _index
    function handleClicked(_index : int)
    {
        console.log("Handle Clicked received in ModBusListBase!")
    }

    // Function that handle hovered into delegate at index: _index
    function handleHovered(_index : int)
    {
        console.log("Handle Hovered received in ModBusListBase!")
    }

    // Function that handle focus change event
    function handleFocusChange(_focusStatus : bool)
    {
        console.log("Handle Focus status change received in ModBusListBase!")
    }

    // Function that set Model for ListView
    function setModel(_model)
    {
        console.log("Set Model called in ModBusListBase!")
    }

    // Function that set Delegate for ListView
    function setDelegate(_delegate)
    {
        console.log("Set Delegate called in ModBusListBase!");
    }
}
