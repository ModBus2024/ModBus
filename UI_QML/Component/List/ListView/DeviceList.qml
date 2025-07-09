import QtQuick 2.15
import "../Delegate"

ModBusListBase
{
    id: root

    ListModel
    {
        id: deviceModelId

        ListElement
        {
            content: "Device 01"
        }
        ListElement
        {
            content: "Device 02"
        }
        ListElement
        {
            content: "Device 03"
        }
    }

    spacing: 5
    clip: true
    model: deviceModelId
    delegate: DeviceDelegate
    {
        parentFlickable: root
        sDeviceText: model.content
    }

    // Override
    // function handleFunction() {}

    // function setDelegate(_delegate)
    // {
    //     root.delegate = _delegate
    // }
}
