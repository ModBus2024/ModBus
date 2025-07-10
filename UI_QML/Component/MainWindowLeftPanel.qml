import QtQuick 2.15
import QtQuick.Layouts 1.3
import QtQuick.Controls 2.5
import ModBus.FormatHelper 1.0
import Style 1.0

import "./List/ListView"

ModBusLeftPanel
{
    id: root

    // Main Title
    RowLayout
    {
        id: modBusTitleContainerRowLayoutId
        objectName: "mainTitleContainerRowLayout"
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
        Layout.fillWidth: true
        Layout.fillHeight: true

        // Elements in RowLayout
        ModBusIcon
        {
            id: mainLeftIconPanel
            objectName: "logoIconModbus"
            implicitWidth: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
            implicitHeight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
            sIconSource: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
        }

        ModBusLabel
        {
            id: modBusLabelLeftPanelId
            objectName: "labelModbus"

            color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
            font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
            font.weight: Font.Normal
            font.family: Style.modBusPoppinsFont.name
            wrapMode: Text.Normal
            text: "Modbus"
        }
    }

    MainWindowOptionMenuList
    {
        id: mainWindowOptionMenuListId
        objectName: "listOptionMenu"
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
    }

    function changeFontSource(_fontSource: string)
    {
        poppinsFont.name = _fontSource
    }
}
