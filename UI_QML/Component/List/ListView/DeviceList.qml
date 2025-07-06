import QtQuick 2.15
import "../Delegate"

ModBusListBase
{
    id: root

    delegate: DeviceDelegate {}

    // Override
    function handleFunction() {}

    function setDelegate(_delegate)
    {
        root.delegate = _delegate
    }
}
