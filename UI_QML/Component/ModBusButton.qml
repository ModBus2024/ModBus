import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0

Rectangle
{
    id: root
    property string backgroundSource_Default: ""
    property string backgroundSource_Hover: ""
    property string backgroundColor_Default: "transparent"
    property string backgroundColor_Hover:  "transparent"
    property bool bHaveBackground: false
    property bool bHoverEnabled: false
    property bool bClickEnabled: true

    visible: true
    color: "transparent"

    // ModBus Button's background (Default)
    Image
    {
        id: backgroundButtonImageId
        anchors.fill: parent
        visible: bHaveBackground
        source: backgroundSource_Default
    }

    // Mouse Area
    MouseArea
    {
        anchors.fill: parent
        hoverEnabled: bHoverEnabled
        onEntered: handleHovered(true)
        onExited: handleHovered(false)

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

    function handleHovered(_bIsEntered: Boolean)
    {
        console.log("Hovered on buton: Call Base handling method...")
        // Default behavior
        if (_bIsEntered)
        {
            if (backgroundSource_Hover != "")
            {
                root.color = backgroundColor_Hover
                backgroundButtonImageId.source = backgroundSource_Hover
            }
            else
            {
                root.color = backgroundColor_Hover
            }
        }
        else
        {
            if (backgroundSource_Default != "")
            {
                root.color = backgroundColor_Default
                backgroundButtonImageId.source = backgroundSource_Default
            }
            else
            {
                root.color = backgroundColor_Default
            }
        }
    }
}
