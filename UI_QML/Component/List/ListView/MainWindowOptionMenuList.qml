import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.5
import ModBus.FormatHelper 1.0
import Style 1.0
import Common 1.0

import "../Delegate"

ModBusListBase
{
    id: root
    nFlickableDir: Qt.Vertical

    spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
    flickableDirection: nFlickableDir
    model: mainMenuModelId
    delegate: MainWindowOptionDelegate
    {
        parentFlickable: root // Set parent flickable for each delegate
        nIndex: model.index
        sOptionIconSource: model.iconSource_Default
        sOptionIconSourceFocus: model.iconSource_Focus
        sOptionContent: model.content
    }

    /*---------------------------------------------TEST MODEL-----------------------------------------------*/
    /* vu.chu: This model just used to test UI. This should be loaded from BackEnd C++*/
    ListModel
    {
        id: mainMenuModelId
        ListElement
        {
            index: 0
            iconSource_Default: "qrc:/Resource/Image/Icon/IconMainMenuChooseConnectMethod.png"
            iconSource_Focus: "qrc:/Resource/Image/Icon/IconMainMenuChooseConnectMethod_Focus.png"
            content: "Connect Method"
        }
        ListElement
        {
            index: 1
            iconSource_Default: "qrc:/Resource/Image/Icon/IconMainMenuHistory.png"
            iconSource_Focus: "qrc:/Resource/Image/Icon/IconMainMenuHistory_Focus.png"
            content: "History"
        }
        ListElement
        {
            index: 2
            iconSource_Default: "qrc:/Resource/Image/Icon/IconMainMenuSetting.png"
            iconSource_Focus: "qrc:/Resource/Image/Icon/IconMainMenuSetting_Focus.png"
            content: "Settings"
        }
        ListElement
        {
            index: 3
            iconSource_Default: "qrc:/Resource/Image/Icon/IconMainMenuHelp.png"
            iconSource_Focus: "qrc:/Resource/Image/Icon/IconMainMenuHelp_Focus.png"
            content: "Help"
        }
    }
    /*-------------------------------------------------------------------------------------------------------*/

    // Override function
    function onInit()
    {
        console.log("Init MainWindowOptionMenuList: ", root.objectName)
        var initDelegate = root.itemAtIndex(nCurrentIndex) // Init index is 0 as default
        if (initDelegate) initDelegate.changeFocus(true)
        else console.log("Init Delegate as index 0 is null! Init Failed!!!")
    }

    function handleClicked(_index)
    {
        console.log("Handle Clicked received in MainWindowOptionMenuList, Index: ", _index)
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
