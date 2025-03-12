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

    refApp: root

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

    // Resize
    Repeater
    {
        model:
        [
            { edge: Qt.LeftEdge,   x: 0, y: 0, w: 5, h: refApp.height, cursor: Qt.SizeHorCursor },
            { edge: Qt.RightEdge,  x: refApp.width - 5, y: 0, w: 5, h: refApp.height, cursor: Qt.SizeHorCursor },
            { edge: Qt.TopEdge,    x: 0, y: 0, w: refApp.width, h: 5, cursor: Qt.SizeVerCursor },
            { edge: Qt.BottomEdge, x: 0, y: refApp.height - 5, w: refApp.width, h: 5, cursor: Qt.SizeVerCursor },
            { edge: Qt.TopLeftCorner,    x: 0, y: 0, w: 10, h: 10, cursor: Qt.SizeFDiagCursor },
            { edge: Qt.TopRightCorner,   x: refApp.width - 10, y: 0, w: 10, h: 10, cursor: Qt.SizeBDiagCursor },
            { edge: Qt.BottomLeftCorner, x: 0, y: refApp.height - 10, w: 10, h: 10, cursor: Qt.SizeBDiagCursor },
            { edge: Qt.BottomRightCorner, x: refApp.width - 10, y: refApp.height - 10, w: 10, h: 10, cursor: Qt.SizeFDiagCursor }
        ]

        delegate: MouseArea
        {
            x: modelData.x
            y: modelData.y
            width: modelData.w
            height: modelData.h
            cursorShape: modelData.cursor
            onPressed: refApp.startSystemResize(modelData.edge)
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

    // Header bar
    MainWindowTopHeaderBar
    {
        id: mainWindowTopHeaderBarId
        objectName: "mainWindowTopHeaderBar"

        refWindow: root

        width: parent.width
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height)) * parent.height / 768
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
        anchors.top: mainWindowTopHeaderBarId.bottom
        anchors.bottom: parent.bottom
        anchors
        {
            // topMargin: FormatHelper.getPadding("connectMethodScene", ModBusUIFormatHelper.TOP_PADDING)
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
