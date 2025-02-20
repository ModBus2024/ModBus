import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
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
            sceneLoaderId.sourceComponent = connectMethodSceneContainerId
            break;
        default:
            break;
        }
    }

    // Main Screen Area: [ModBus2024][UI] Create MainScreen #24
    Component
    {
        id: connectMethodSceneContainerId
        ConnectMethodScene
        {
            id: connectMethodSceneId
        }
    }

    // Loader: Load and change Scene when Option List changed focus
    Item
    {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors
        {
            topMargin: FormatHelper.getPadding("connectMethodScene", ModBusUIFormatHelper.TOP_PADDING)
            leftMargin: FormatHelper.getPadding("connectMethodScene", ModBusUIFormatHelper.LEFT_PADDING)
            bottomMargin: FormatHelper.getPadding("connectMethodScene", ModBusUIFormatHelper.BOTTOM_PADDING)
            rightMargin: FormatHelper.getPadding("connectMethodScene", ModBusUIFormatHelper.RIGHT_PADDING)
        }

        StackView
        {
            id: mainWindowSceneStackViewId
            anchors.fill: parent
            initialItem: Loader
            {
                id: sceneLoaderId
                sourceComponent: connectMethodSceneContainerId
                onLoaded: item.gModBusStack = mainWindowSceneStackViewId
            }
        }
    }
}
