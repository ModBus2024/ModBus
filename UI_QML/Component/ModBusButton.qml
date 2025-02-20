import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0

Rectangle
{
    id: root
    property string backgroundSource_Default: ""
    property string backgroundSource_Hover: ""
    property bool bHaveBackground: false
    property bool bHoverEnabled: false
    property bool bClickEnabled: true

    color: "transparent"

    // Button's background
    Image
    {
        id: backgroundButtonImageId
        anchors.fill: parent
        visible: bHaveBackground
        clip: false
        source: backgroundSource_Default
    }

    // Mouse Area
    MouseArea
    {
        anchors.fill: parent
        hoverEnabled: bHoverEnabled
        onEntered: backgroundButtonImageId.source = backgroundSource_Hover
        onExited:backgroundButtonImageId.source = backgroundSource_Default

        onClicked:
        {
            if (bClickEnabled == true)
            {
                // Handle click button here
                handleClicked()

            }
            else
            {
                console.log("Clicked is not enabled for button: %s", objectName)
            }
        }
    }

    // Virtual functions. Override these function when use in inherrited component
    function handleClicked()
    {
        console.log("Clicked on button: %s", objectName)
    }
}
