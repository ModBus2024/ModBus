import QtQuick 6.0
import QtQuick.Controls 6.0

Item
{
    id: mainWindowId
    width: 1080
    height: 768
    visible: True

    Rectangle
    {
        id: mainWindow_TopHeaderBarId
        color: "#121212"
        width: parent.width
        height: parent.height / 20
        anchors
        {
            top: parent.top
        }
    }

    Rectangle
    {
        id: mainWindow_LeftOptionPanelId
        color: "#121212"
        width: parent.width / 5
        anchors
        {
            top: mainWindow_TopHeaderBarId.bottom
            bottom: parent.bottom
            left: parent.left
        }
    }

    Rectangle
    {
        id: mainWindow_MainScreenId
        color: "#005642"
        anchors
        {
            left: mainWindow_LeftOptionPanelId.right
            bottom: parent.bottom
            top: mainWindow_TopHeaderBarId.bottom
            right: parent.right
        }
    }
}
