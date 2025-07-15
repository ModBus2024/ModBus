import QtQuick 2.15
import "../Delegate"

ModBusListBase
{
    id: root

    // nCurrentIndex: 1

    // This model just used to test UI. This should be loaded from BackEnd C++
    ListModel
    {
        id: deviceModelId

        ListElement
        {
            index: 0
            content: "Device 01"
        }
        ListElement
        {
            index: 1
            content: "Device 02"
        }
        ListElement
        {
            index: 2
            content: "Device 03"
        }
    }

    spacing: 5
    clip: true
    model: deviceModelId
    delegate: DeviceDelegate
    {
        parentFlickable: root // Set parent flickable for each delegate
        nIndex: model.index
        sDeviceText: model.content
    }

    // Override function
    function onInit()
    {
        console.log("Init DeviceList: ", root.objectName)
        var initDelegate = root.itemAtIndex(nCurrentIndex)
        if (initDelegate) initDelegate.changeFocus(true)
        else console.log("Init Delegate as index 0 is null! Init Failed!!!")
    }

    function handleClicked(_index)
    {
        console.log("Handle Clicked received in DeviceList, Index: ", _index)
        if (_index !== nCurrentIndex)
        {
            console.log("Change focus from index ", nCurrentIndex, " to index ", _index)
            var currentDelegate = root.itemAtIndex(nCurrentIndex)
            var nextDelegate = root.itemAtIndex(_index)
            if (currentDelegate && nextDelegate)
            {
                currentDelegate.changeFocus(false)
                nextDelegate.changeFocus(true)
                nCurrentIndex = _index
            }
            else
            {
                console.log("One of 2 delegate is InValid! Skip handle Clicked!!")
            }
        }
    }

    Component.onCompleted: onInit()
}
