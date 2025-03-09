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
    objectName: "MainWindow"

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


    MainWindowTopHeaderBar
    {
        id: mainWindowTopHeaderBarId
        objectName: "mainWindowTopHeaderBar"
        width: parent.width
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height)) * parent.height / 768

        // anchors
        // {
        //     top: parent.top
        //     left: parent.left
        //     bottom: parent.bottom
        //     right: parent.right

        //     // topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
        //     // leftMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.LEFT_PADDING)
        //     // bottomMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.BOTTOM_PADDING)
        //     // rightMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.RIGHT_PADDING)
        // }
    }

    // Loader: Load and change Scene when Option List changed focus
    Item
    {
        id: mainWindowSceneStackViewContainerId
        objectName: "mainWindowSceneStackViewContainerId"


        width: 848 * parent.width / 1080
        height: 732 * parent.height / 768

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

        property var paddingArr: [anchors.topMargin, anchors.leftMargin, anchors.bottomMargin, anchors.rightMargin]

        // Component.onCompleted:
        // {
        //     // Adjust Size
        //     // Common.adjustSize(root, this, paddingArr)
        // }

        StackView
        {
            id: mainWindowSceneStackViewId
            objectName: "mainWindowSceneStackViewId"
            width: parent.width
            height: parent.height
            anchors.centerIn: parent
            initialItem: Loader
            {
                anchors.fill: parent
                id: sceneLoaderId
                sourceComponent: connectMethodSceneContainerId
                onLoaded: item.gModBusStack = mainWindowSceneStackViewId
            }
        }
    }
}
