import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.9
import ModBus.FormatHelper 1.0
import Style 1.0

Rectangle
{
    id: root
    objectName: "selectRowCollapsedRect"

    property string sModeUpdate: ""
    // vu.chu: Default read mode is manually
    property int nCurrentReadMode: ModBusUIFormatHelper.READMODE_MANUALLY
    signal requestChangeReadMode(_readMode : int)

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
        changeSelectRowExpandedRectIdVisible(focus)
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
                Layout.fillHeight: true
                anchors.right: parent.right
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
                        id: dropDownExpandedManuallyContainerId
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
                        MouseArea
                        {
                            anchors.fill: parent
                            onClicked: changeReadMode(ModBusUIFormatHelper.READMODE_MANUALLY)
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
                        id: dropDownExpandedAutoContainerId
                        width: parseFloat(FormatHelper.getProperty("labelDropdownExpandedAutowithaperiodtime", ModBusUIFormatHelper.Width))
                        Layout.fillHeight: true

                        ModBusLabel
                        {
                            id: labelDropdownExpandedAutoId
                            objectName: "labelDropdownExpandedAutowithaperiodtime"

                            color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                            font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                            font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                            font.family: Style.modBusPoppinsFont.name
                            text: "Auto with a period time"
                            anchors.fill: parent
                        }
                        MouseArea
                        {
                            anchors.fill: parent
                            onClicked: changeReadMode(ModBusUIFormatHelper.READMODE_PERIOD)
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
    function changeSelectRowExpandedRectIdVisible(_visible: bool)
    {
        chevronIconId.objectName = _visible ? "iconChevronUp" : "iconChevronDown"
        var animationRef = _visible ? dropdownExpandedAnimationId : dropdownCollapsedAnimationId
        animationRef.start()
    }

    // Function called when choose read mode
    function changeReadMode(_newMode : int)
    {
        // Collapse dropdown rect & update sModeText to _sText
        root.focus = !root.focus
        if (nCurrentReadMode !== _newMode)
        {
            // If new mode is difference from current -> Request readValueControllerId to change readMode
            requestChangeReadMode(_newMode)
        }
    }

    // Function callback on readModeChange event
    function onReadModeChanged(_mode, _status)
    {
        if (_status)
        {
            // Read mode change successfully
            console.log("Change ReadMode to ", _mode, " successfully in ModBusDropDown")
            sModeUpdate = (_mode === ModBusUIFormatHelper.READMODE_MANUALLY) ? labelDropdownExpandedManuallyId.text : labelDropdownExpandedAutoId.text
            nCurrentReadMode = _mode
        }
        else
        {
            // Read mode change failed
            console.log("Change ReadMode to ", _mode, " failed in ModBusDropDown!")
        }
    }
}
