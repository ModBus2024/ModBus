import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0
import Common 1.0

import "../Scene"
import "../Component"

WindowBase
{
    id: root
    objectName: "tcpWindow"

    // Function to switch scene by focus option index
    function switchPage(index)
    {
        switch(index)
        {
        case 0:
            sceneLoaderId.sourceComponent = tcpSettingsSceneContainerId
            break;
        default:
            break;
        }
    }

    // Main Screen Area: [ModBus2024][UI] Create MainScreen #24
    Component
    {
        id: tcpSettingsSceneContainerId
        TCPSettingsScene
        {
            id: tcpSettingsSceneId
        }
    }

    // Header bar
    MainWindowTopHeaderBar
    {
        id: mainWindowTopHeaderBarId
        objectName: "mainWindowTopHeaderBar"

        sourceWindow: root
        width: parent.width
        // vuchu: HardCode for TCP window -> Should be changed later (603 val)
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height)) * parent.height / 603
    }

    // Resize
    ModBusResizer
    {
        sourceWindow: root
    }

    ConnectWindowLeftPanel
    {
        sIconConnectMethod: "iconWifiLeftPanel"
        sConnectMethodText: "TCP"

        color: "transparent"
        // width: 200 * parent.width / 920
        // height: 567 * parent.height / 603
        anchors
        {
            left: parent.left
            right: mainWindowSceneStackViewContainerId.right
            top: mainWindowTopHeaderBarId.bottom
            bottom: parent.bottom
        }
    }

    // Loader: Load and change Scene when Option List changed focus
    Item
    {
        id: mainWindowSceneStackViewContainerId
        objectName: "mainWindowSceneStackViewContainerId"

        property var paddingArr: [anchors.topMargin, anchors.leftMargin, anchors.bottomMargin, anchors.rightMargin]

        // vuchu: HardCode for TCP window -> Should be changed later
        width: 720 * parent.width / 920
        height: 567 * parent.height / 603
        anchors
        {
            left: parent.left
            // right: parent.right
            top: mainWindowTopHeaderBarId.bottom
            bottom: parent.bottom
            leftMargin: FormatHelper.getPadding("tcpSettingsScene", ModBusUIFormatHelper.LEFT_PADDING)
            bottomMargin: FormatHelper.getPadding("tcpSettingsScene", ModBusUIFormatHelper.BOTTOM_PADDING)
            rightMargin: FormatHelper.getPadding("tcpSettingsScene", ModBusUIFormatHelper.RIGHT_PADDING)
        }

        StackView
        {
            id: mainWindowSceneStackViewId
            objectName: "mainWindowSceneStackViewId"

            width: parent.width
            height: parent.height
            anchors.centerIn: parent
            initialItem: Loader
            {
                id: sceneLoaderId

                anchors.fill: parent
                sourceComponent: tcpSettingsSceneContainerId
                onLoaded: item.gModBusStack = mainWindowSceneStackViewId
            }
        }
    }

    // vuchu: HardCode for TCP window -> Should be changed later
    Component.onCompleted:
    {
        width = 920
        height = 603
    }
}
