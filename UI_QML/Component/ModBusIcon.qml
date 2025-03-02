import QtQuick 2.15
import QtQuick.Controls 2.9
import ModBus.FormatHelper 1.0

Rectangle
{
    id: root
    visible: true 
    property string sIconSource: ""
    color: "transparent"

    Image
    {
        id: iconBackgroundId 
        anchors.fill: parent
        source: sIconSource
    }
}
