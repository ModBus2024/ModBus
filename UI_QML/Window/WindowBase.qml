import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Window 2.0
import ModBus.FormatHelper 1.0
import Style 1.0

ApplicationWindow
{
    width: FormatHelper.getWindowSize(0)
    height: FormatHelper.getWindowSize(1)
    visible: true

    // vuchu: This mouse area used to change focus property of TCP Scene each time clicked into Window's EmptySpace
    MouseArea
    {
        id: forceFocusSceneId
        anchors.fill: parent
        onClicked: forceActiveFocus()
    }
    // MainBackground Rectangle
    Rectangle
    {
        id: rootContainerRectId
        anchors.fill: parent
        color: Style.background_bar
    }

    // Hide default top header bar of window
    flags: Qt.FramelessWindowHint | Qt.Window

    // Center the window in the primary screen (Native env only)
    Component.onCompleted: {
        x = Screen.width / 2 - width / 2
        y = Screen.height / 2 - height / 2
    }
}
