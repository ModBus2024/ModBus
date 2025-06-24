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
    property string backgroundColor_Hover: "transparent"
    property bool bHaveBackground: false
    property bool bHoverEnabled: false
    property bool bClickEnabled: true
    property int currentState: 0
    property int mouseAreaZ: 3
    property bool bIsVisible: true

    signal testStateChanged(int newState)

    visible: bIsVisible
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
        z: root.mouseAreaZ
        anchors.fill: parent
        hoverEnabled: bHoverEnabled
        onEntered:
        {
            // updateState(ModBusUIFormatHelper.CONNECT_HOVER)
            handleHovered(true);
        }

        onExited:
        {
            // updateState(ModBusUIFormatHelper.CONNECT_DEFAULT)
            handleHovered(false);
        }

        onClicked:
        {
            // updateState(ModBusUIFormatHelper.CONNECT_LOADING)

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

        // onReleased: updateState(ModBusUIFormatHelper.CONNECT_HOVER)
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
        root.color = (_bIsEntered) ? backgroundColor_Hover : backgroundColor_Default;
        if (bHaveBackground)
        {
            backgroundButtonImageId.source = (_bIsEntered) ? backgroundSource_Hover : backgroundSource_Default;
        }
    }

    function updateState(_newState: int)
    {
        if (currentState !== _newState)
        {
            currentState = _newState
            testStateChanged(_newState)
        }
    }

    function setBackgroundColor(_newColor: string)
    {
        root.color = _newColor;
    }
}
