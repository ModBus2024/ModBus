import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.9
import ModBus.FormatHelper 1.0
import Style 1.0

Rectangle
{
    id: root
    objectName: "selectRowRect"

    property string sIconName: ""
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
        // pixelAligned: true
    }

    MouseArea
    {
        id: testMouseAreaId
        z: 10
        onClicked: testRectId.visible = !testRectId.visible
        anchors.fill: parent
    }

    Rectangle
    {
        id: dropdownRectId
        objectName: "dropdownRect"

        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

        anchors
        {
            top: parent.top
            left: parent.left
            topMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.TOP_PADDING)
            leftMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.LEFT_PADDING)
            // bottomMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.BOTTOM_PADDING)
            // rightMargin: FormatHelper.getPadding(objectName, ModBusUIFormatHelper.RIGHT_PADDING)
        }

        RowLayout
        {
            id: dropdownRowLayoutId
            objectName: "dropdownRowLayout"

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

            anchors.fill: parent

            Rectangle
            {
                width: parseFloat(FormatHelper.getProperty("labelDropdown", ModBusUIFormatHelper.Width))
                // height: parseFloat(FormatHelper.getProperty("labelDropdown", ModBusUIFormatHelper.Height))

                // color: "red"
                Layout.fillHeight: true
                ModBusLabel
                {
                    id: labelDropdownId
                    objectName: "labelDropdown"

                    color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                    font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                    font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                    font.family: Style.modBusPoppinsFont.name
                    text: sModeUpdate

                    // width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    // height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                    anchors.fill: parent
                }
            }

            ModBusIcon
            {
                id: chevronIconId
                objectName: sIconName

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                // height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                Layout.fillHeight: true

                //Layout.fillHeight: true
                Layout.alignment: Qt.AlignVCenter

                // Set default properties
                sIconSource: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            }
        }
    }

    Rectangle
    {
        id: testRectId
        visible: false
        width: parent.width
        height: 120

        color: "red"

        anchors
        {
            top: parent.bottom
            left: parent.left
            topMargin: 4
        }

        onVisibleChanged:
        {
            if (visible)
            {
                testAnimationId.start()
            }
        }
    }

    SequentialAnimation {
        id: testAnimationId
        PropertyAction { target: testRectId; property: "visible"; value: true }
        NumberAnimation { target: testRectId; property: "height"; from: 0; to: 120; duration: 300; easing.type: Easing.OutQuad }
    }

}



