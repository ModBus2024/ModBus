import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import Qt5Compat.GraphicalEffects
import ModBus.FormatHelper 1.0
import Style 1.0

Page
{
    id: root
    visible: true

    property var gModBusStack: StackView.view
    property real nRadius: 20
    property string backgroundSource: ""

    // vuchu: This mouse area used to change focus property of TCP Scene each time clicked into Scene's EmptySpace
    MouseArea
    {
        id: forceFocusSceneId
        anchors.fill: parent
        onClicked: forceActiveFocus()
    }

    Rectangle
    {
        // id: backgroundContainerRectId

        visible: true
        anchors.fill: parent
        color: Style.background_bar
    }

    Image
    {
        id: backgroundImageId
        visible: false
        anchors.fill: parent
        source: backgroundSource
    }

    Rectangle
    {
        id: backgroundContainerRectId

        visible: false
        anchors.fill: parent
        color: Style.background_mainScreen
    }

    OpacityMask
    {
        id: backgroundOpacityMaskId

        width: root.width + root.nRadius
        height: root.height + root.nRadius

        source: (root.backgroundSource == "") ? backgroundContainerRectId : backgroundImageId
        maskSource: Rectangle
        {
            width: root.width + root.nRadius
            height: root.height + root.nRadius
            radius: root.nRadius
        }
    }
}
