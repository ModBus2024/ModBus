import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

import "../.."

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
    property string sOptionIconSource: ""
    property string sOptionIconSourceFocus: ""
    property string sOptionContent: ""
    property bool bIsFocus: false

    // Signal that handle whenever delegate was choosed
    signal focusChange(_focus:bool)

    visible: bIsVisible
    color: backgroundColor_Default
    objectName: "listOptionMenuDelegate"

    radius: 8

    // Main content row layout
    RowLayout
    {
        id: contentRowLayoutId
        objectName: "contentRowLayout"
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
        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

        ModBusIcon
        {
            id: optionIconId
            objectName: "mainWindowOptionIcon"
            implicitWidth: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            implicitHeight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
            sIconSource: sOptionIconSource
        }

        ModBusLabel
        {
            id: optionContentId
            objectName: "mainWindowOptionContent"
            color: Style.fontColor_UnFocus // #D1D1D1
            font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
            font.weight: Font.Normal
            font.family: Style.modBusPoppinsFont.name
            wrapMode: Text.Normal
            text: sOptionContent
            horizontalAlignment: Text.AlignLeft
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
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
                console.log("Clicked is not enabled for Delegate MainWindowOptionDelegate")
            }
        }
    }

    // Override Methods
    function onInit()
    {
        console.log("Initialization Called for MainWindowOptionDelegate")
        if (parentFlickable)
        {
            root.width = parentFlickable.width
            root.height = parseFloat(FormatHelper.getProperty(root.objectName, ModBusUIFormatHelper.Height))
        }
        else
        {
            console.log("Parent Flickable is NULL! Skip init delegate at index: ", nIndex)
        }
    }

    function onFinalize()
    {
        console.log("Finalization Called for MainWindowOptionDelegate")
    }

    function handleClicked()
    {
        console.log("Clicked on Delegate MainWindowOptionDelegate Index: ", nIndex)
        if (parentFlickable) parentFlickable.handleClicked(nIndex) // callback
        else console.log("Parent Flickable is null! Skipped!")
    }

    function handleHovered(_bIsEntered: Boolean)
    {
        console.log("Hovered on Delegate MainWindowOptionDelegate Index: ", nIndex)
        if (bIsFocus) return // Do not perform handleHovered when delegate is focusing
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
        optionIconId.sIconSource = _focus ? sOptionIconSourceFocus : sOptionIconSource
        optionContentId.color = _focus ? Style.fontColor_UnFocus : Style.fontColor
    }

    Component.onCompleted: onInit() // Call Initialization function when component loaded completely
}
