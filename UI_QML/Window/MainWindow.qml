import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import Style 1.0

import "../Scene"

WindowBase
{
    id: root

    // Function to switch scene by focus option index
    function switchPage(index)
    {
        switch(index)
        {
        case 0:
            sceneLoaderId.sourceComponent = connectMethodSceneId
            break;
//        case 1:
//            settingsLoader.sourceComponent =  displayPage
//            break;
//        case 2:
//            settingsLoader.sourceComponent =  bluetoothPage
//            break;
//        case 3:
//            settingsLoader.sourceComponent =  mytripPage
//            break;
        }
    }

    // Main Screen Area: [ModBus2024][UI] Create MainScreen #24
    Component
    {
        id: connectMethodSceneId
        ConnectMethodScene
        {

        }
    }

    // Loader: Load and change Scene when Option List changed focus
    Item
    {
        Layout.fillWidth: true
        Layout.fillHeight: true
        StackView
        {
            id: mainWindowSceneStackViewId
            anchors.fill: connectMethodSceneId
            initialItem: Loader
            {
                id: sceneLoaderId
                sourceComponent: connectMethodSceneId
                onLoaded: item.gModBusStack = mainWindowSceneStackViewId
            }
        }
    }
}
