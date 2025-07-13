import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import Qt5Compat.GraphicalEffects
import ModBus.FormatHelper 1.0
import Style 1.0
import "../../"

ModBusDelegateBase
{
    id: root

    property color backgroundColor_Default: "transparent"
    property color backgroundColor_Hover: Style.background_bar_hoverColor
    property color backgroundColor_Focus: Style.styleColor
    property bool bHoverEnabled: true
    property bool bClickEnabled: true
    property int mouseAreaZ: 100
    property bool bIsVisible: true
    property string sDeviceText: ""
    property bool bIsFocus: false
    property real nRadius: 8
    // property string backgroundSource: ""

    // Signal that handle whenever delegate was choosed
    signal focusChange(_focus:bool)

    // anchors.fill: parent
    visible: bIsVisible
    // color: "#005642"
    color: backgroundColor_Default
    // radius: 8

    ModBusLabel
    {
        id: labelDeviceId
        objectName: "labelDevice"

        anchors
        {
            top: parent.top
            left: parent.left
            bottom: parent.bottom
            right: parent.right
            topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
            leftMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.LEFT_PADDING)
            bottomMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.BOTTOM_PADDING)
            rightMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.RIGHT_PADDING)
        }
        color: Style.fontColor
        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
        font.family: Style.modBusPoppinsFont.name
        text: sDeviceText
        horizontalAlignment: Text.AlignLeft
        Layout.fillWidth: true
        Layout.fillHeight: true
    }

    // Mouse Area
    MouseArea
    {
        z: root.mouseAreaZ
        anchors.fill: parent
        hoverEnabled: bHoverEnabled
        onEntered:
        {
            if (bHoverEnabled) handleHovered(true);
        }

        onExited:
        {
            if (bHoverEnabled) handleHovered(false);
        }

        onClicked:
        {
            if (bClickEnabled == true)
            {
                // Handle click button here
                handleClicked()
            }
            else
            {
                console.log("Clicked is not enabled for Delegate Device")
            }
        }
    }

    // Rectangle
    // {
    //     id: backgroundImageId

    //     visible: false
    //     anchors.fill: parent
    //     color: Style.background_bar
    // }

    Rectangle
    {
        id: backgroundContainerRectId

        visible: false
        anchors.fill: parent
        width: root.width + 20
        height: root.height
        // anchors
        // {
        //     top: root.top
        //     bottom: root.bottom
        //     right: root.right
        // }
        color: Style.background_bar
        // color: "red"
    }

    OpacityMask
    {
        id: backgroundOpacityMaskId

        width: root.width + root.nRadius
        height: root.height
        invert: true
        anchors
        {
            top: root.top
            bottom: root.bottom
            right: root.right
        }
        // source: (root.backgroundSource == "") ? backgroundContainerRectId : backgroundImageId
        source: backgroundContainerRectId
        maskSource: Rectangle
        {
            width: root.width + root.nRadius
            height: root.height
            radius: root.nRadius
            color: "blue"
        }
    }

    // Override Methods
    function onInit()
    {
        console.log("Initialization Called for DeviceDelegate")
        if (parentFlickable)
        {
            root.width = parentFlickable.width
            root.height = 48
        }
        else
        {
            console.log("Parent Flickable is NULL! Skip init delegate at index: ", nIndex)
        }
    }

    function onFinalize()
    {
        console.log("Finalization Called for DeviceDelegate")
    }

    function handleClicked()
    {
        console.log("Clicked on Delegate DeviceDelegate Index: ", nIndex)
        if (parentFlickable)
        {
            parentFlickable.handleClicked(nIndex) // callback
        }
        else
        {
            console.log("Parent Flickable is null! Skipped!")
        }
    }

    function handleHovered(_bIsEntered: Boolean)
    {
        console.log("Hovered on Delegate DeviceDelegate Index: ", nIndex)
        if (bIsFocus)
        {
            return // Do not perform handleHovered when delegate is focusing
        }
        // Default behavior
        root.color = (_bIsEntered) ? backgroundColor_Hover : backgroundColor_Default;
    }

    function setBackgroundColor(_newColor: string)
    {
        root.color = _newColor;
    }

    // Function change focus status of delegate
    function changeFocus(_focus)
    {
        bIsFocus = _focus
        root.color = _focus ? backgroundColor_Focus : backgroundColor_Default
        // optionIconId.sIconSource = _focus ? sOptionIconSourceFocus : sOptionIconSource
        labelDeviceId.color = _focus ? Style.fontColor_UnFocus : Style.fontColor
    }

    Component.onCompleted: onInit() // Call Initialization function when component loaded completely
}
