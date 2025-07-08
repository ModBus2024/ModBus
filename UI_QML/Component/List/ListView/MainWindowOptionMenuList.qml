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
}
