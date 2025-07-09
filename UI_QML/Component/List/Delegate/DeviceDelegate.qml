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

    property string sDeviceText: ""
    property real nRadius: 20

    // anchors.fill: parent
    color: "#005642"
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
            // rightMargin: 70
        }
        color: Style.fontColor
        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
        font.family: Style.modBusPoppinsFont.name
        text: sDeviceText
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
        // height: root.height + root.nRadius
        source: (root.backgroundSource === "") ? backgroundContainerRectId : root
        maskSource: Rectangle
        {
            width: root.width + root.nRadius
            // height: root.height + root.nRadius
            radius: root.nRadius
        }
    }

    // Override
    function onInit()
    {
        console.log("Initialization Called on Device Delegate!")
        if (parentFlickable)
        {
            root.width = parentFlickable.width
            root.height = 48
        }
    }

    // function handleFunction() {}

    Component.onCompleted: onInit()
}
