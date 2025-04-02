import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.9
import ModBus.FormatHelper 1.0
import Style 1.0

Rectangle
{
    id: root
    objectName: "selectRowCollapsedRect"

    // property string sIconName: ""
    property string sModeUpdate: ""

    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

    visible: true
    color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
    radius: 4
    border
    {
        color: "#888888"
        width: 0.5
        pixelAligned: true
    }

    onFocusChanged:
    {
        changeselectRowExpandedRectIdVisible(focus)
    }

    Rectangle
    {
        id: dropdownCollapsedRectId
        objectName: "dropdownCollapsedRect"

        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

        anchors
        {
            top: parent.top
            left: parent.left
            topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
            leftMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.LEFT_PADDING)
        }

        RowLayout
        {
            id: dropdownCollapsedRowLayoutId
            objectName: "dropdownCollapsedRowLayout"

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

            anchors.fill: parent

            Rectangle
            {
                width: parseFloat(FormatHelper.getProperty("labelDropdownCollapsed", ModBusUIFormatHelper.Width))

                Layout.fillHeight: true
                ModBusLabel
                {
                    id: labelDropdownCollapsedId
                    objectName: "labelDropdownCollapsed"

                    color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                    font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                    font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                    font.family: Style.modBusPoppinsFont.name
                    text: sModeUpdate

                    anchors.fill: parent
                }
            }

            ModBusIcon
            {
                id: chevronIconId
                objectName: "iconChevronDown"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                // height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                Layout.fillHeight: true
                anchors.right: parent.right

                //Layout.fillHeight: true
                Layout.alignment: Qt.AlignVCenter

                // Set default properties
                sIconSource: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            }
        }
    }

    Rectangle
    {
        id: selectRowExpandedRectId
        objectName: "selectRowExpandedRect"

        visible: false
        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
        anchors
        {
            top: parent.bottom
            left: parent.left
            topMargin: 4
        }
        Rectangle
        {
            anchors.fill: parent
            color: "transparent"
            radius: 4
            border
            {
                color: "#888888"
                width: 0.5
                pixelAligned: true
            }

            Rectangle
            {
                anchors
                {
                    top: parent.top
                    left: parent.left
                    bottom: parent.bottom
                    right: parent.right
                    topMargin: FormatHelper.getPadding("dropdownCollapsedRect", ModBusUIFormatHelper.TOP_PADDING)
                    leftMargin: FormatHelper.getPadding("dropdownCollapsedRect", ModBusUIFormatHelper.LEFT_PADDING)
                    bottomMargin: FormatHelper.getPadding("dropdownCollapsedRect", ModBusUIFormatHelper.BOTTOM_PADDING)
                    rightMargin: FormatHelper.getPadding("dropdownCollapsedRect", ModBusUIFormatHelper.RIGHT_PADDING)
                }

                ColumnLayout
                {
                    id: dropdownExpandedColumnLayoutId
                    objectName: "dropdownExpandedColumnLayout"

                    spacing: parseFloat(FormatHelper.getProperty("dropdownExpandedColumnLayout", ModBusUIFormatHelper.Spacing))

                    anchors.fill: parent

                    Rectangle
                    {
                        width: parseFloat(FormatHelper.getProperty("labelDropdownExpandedManually", ModBusUIFormatHelper.Width))

                        Layout.fillHeight: true
                        ModBusLabel
                        {
                            id: labelDropdownExpandedManuallyId
                            objectName: "labelDropdownExpandedManually"

                            color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                            font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                            font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                            font.family: Style.modBusPoppinsFont.name
                            text: "Manually"

                            anchors.fill: parent
                        }
                    }

                    Rectangle
                    {
                        height: 12

                        Layout.fillWidth: true

                        color: "transparent"

                        Image
                        {
                            id: separatorId
                            visible: true
                            source: "qrc:/Resource/Image/Icon/Separator.png"

                            width: parent.width

                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    Rectangle
                    {
                        width: parseFloat(FormatHelper.getProperty("labelDropdownExpandedAutowithaperiodtime", ModBusUIFormatHelper.Width))

                        Layout.fillHeight: true
                        ModBusLabel
                        {
                            id: labelDropdownExpandedAutowithaperiodtimeId
                            objectName: "labelDropdownExpandedAutowithaperiodtime"

                            color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                            font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                            font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                            font.family: Style.modBusPoppinsFont.name
                            text: "Auto with a period time"

                            anchors.fill: parent
                        }
                    }
                }
            }
        }
    }

    SequentialAnimation {
        id: dropdownExpandedAnimationId

        PropertyAction
        {
            target: selectRowExpandedRectId
            property: "visible"
            value: true
        }

        NumberAnimation
        {
            target: selectRowExpandedRectId
            property: "height"
            from: 0
            to: parseFloat(FormatHelper.getProperty("selectRowExpandedRect", ModBusUIFormatHelper.Height))
            duration: 1000
            easing.type: Easing.OutQuad
        }
    }

    SequentialAnimation {
        id: dropdownCollapsedAnimationId

        PropertyAction
        {
            target: selectRowExpandedRectId
            property: "visible"
            value: true
        }

        NumberAnimation
        {
            target: selectRowExpandedRectId
            property: "height"
            from: parseFloat(FormatHelper.getProperty("selectRowExpandedRect", ModBusUIFormatHelper.Height))
            to: 0
            duration: 1000
            easing.type: Easing.OutQuad
        }
    }

    // Methods
    function changeselectRowExpandedRectIdVisible(_visible: bool)
    {
        chevronIconId.objectName = _visible ? "iconChevronUp" : "iconChevronDown"
        var animationRef = _visible ? dropdownExpandedAnimationId : dropdownCollapsedAnimationId
        animationRef.start()
    }
}
