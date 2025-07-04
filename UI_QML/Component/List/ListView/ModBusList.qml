import QtQuick 2.15
import "../Delegate/ModBusDelegate.qml"

ListView
{
    id: root

    anchors.fill: parent

    delegate: ModBusDelegate {}

    // Virtual
    function handleFunction()
    {
        console.log("")
    }

    function setDelegate(_delegate)
    {
        root.delegate = _delegate
    }
}
