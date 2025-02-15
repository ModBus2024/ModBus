import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Window 2.0

ApplicationWindow
{
    width: 1080
    height: 768
    visible: true

    // MainBackground Rectangle
    Rectangle
    {
        id: rootContainerRectId
        anchors.fill: parent
        color: "#121212"
    }

    // Hide default top header bar of window
    flags: Qt.FramelessWindowHint

    // Center the window in the primary screen (Native env only)
    Component.onCompleted: {
        x = Screen.width / 2 - width / 2
        y = Screen.height / 2 - height / 2
    }
}
