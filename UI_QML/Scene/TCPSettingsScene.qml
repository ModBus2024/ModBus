import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

import "../Component"

BaseScene
{
    id: root
    objectName: "tcpSettingsScene"

    Rectangle
    {
        id: tcpSettingsSceneRectId
        objectName: "tcpSettingsRect"

        color: Style.background_mainScreen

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

        ColumnLayout
        {
            id: tcpSettingsSceneColumnLayoutId
            objectName: "tcpSettingsSceneColumnLayout"

            anchors
            {
                top: parent.top
                left: parent.left
                right: parent.right
            }

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

            // Layout.fillWidth: true

            ModBusLabel
            {
                id: labelTCPSettingsId
                objectName: "labelTCPSettings"

                color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                font.family: Style.modBusPoppinsFont.name
                text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                // Layout.fillHeight: true
            }

            RowLayout
            {
                id: tcpConfigurationRowLayoutId
                objectName: "tcpConfigurationRowLayout"

                spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                // Layout.fillWidth: true

                ColumnLayout
                {
                    id: tcpIPAddressColumnLayoutId
                    objectName: "tcpIPAddressColumnLayout"

                    spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                    // Layout.fillHeight: true

                    ModBusLabel
                    {
                        id: labelTCPIPAddressId
                        objectName: "labelTCPIPAddress"

                        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                        font.family: Style.modBusPoppinsFont.name
                        text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)

                        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                        // Layout.fillHeight: true
                    }

                    RowLayout
                    {
                        id: tcpIPAddressTextFieldRowLayoutId
                        objectName: "tcpIPAddressTextFieldRowLayout"

                        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                        // Layout.fillWidth: true

                        ModBusTextField
                        {
                            numberTest: 192
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                        }

                        ModBusTextField
                        {
                            numberTest: 168
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                        }

                        ModBusTextField
                        {
                            numberTest: 0
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                        }

                        ModBusTextField
                        {
                            numberTest: 7
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                        }
                    }
                }

                ColumnLayout
                {
                    id: tcpPortColumnLayoutId
                    objectName: "tcpPortColumnLayout"

                    spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                    ModBusLabel
                    {
                        id: labelTCPPortId
                        objectName: "labelTCPPort"

                        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                        font.family: Style.modBusPoppinsFont.name
                        text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)

                        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                        // Layout.fillHeight: true
                    }

                    ModBusTextField
                    {
                        numberTest: 502
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                    }
                }

                ColumnLayout
                {
                    id: tcpSlaveIDColumnLayoutId
                    objectName: "tcpSlaveIDColumnLayout"

                    spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                    ModBusLabel
                    {
                        id: labelTCPSlaveIDId
                        objectName: "labelTCPSlaveID"

                        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                        font.family: Style.modBusPoppinsFont.name
                        text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)

                        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                        // Layout.fillHeight: true
                    }

                    RowLayout
                    {
                        id: tcpSlaveIDRowLayoutId
                        objectName: "tcpSlaveIDRowLayout"

                        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                        ModBusTextField
                        {
                            numberTest: 2
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                        }

                        ModBusSpinBox
                        {
                            id: tcpSlaveSpinBoxId
                            objectName: "tcpSlaveSpinBox"

                            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                        }
                    }
                }
            }

            RowLayout
            {
                id: tcpConnectHandlerRowLayoutId
                objectName: "tcpConnectHandlerRowLayout"

                spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                ColumnLayout
                {
                    id: tcpUpdateModeColumnLayoutId
                    objectName: "tcpUpdateModeColumnLayout"

                    spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                    ModBusLabel
                    {
                        id: labelTCPUpdateModeId
                        objectName: "labelTCPUpdateMode"

                        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                        font.family: Style.modBusPoppinsFont.name
                        text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)

                        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                        // Layout.fillHeight: true
                    }

                    ModBusDropdown
                    {
                        sModeUpdate: "Manually"
                        sIconName: "iconChevronDown"
                    }
                }

                // Rectangle
                // {
                //     visible: true
                //     color: "red"
                //     Layout.fillWidth: true
                // }
            }

            Rectangle
            {
                // width: tcpSettingsSceneRectId.width
                height: 24

                Layout.fillWidth: true

                color: "transparent"
                Image {
                    id: separatorId
                    source: "qrc:/Resource/Image/Icon/Separator.png"

                    width: parent.width

                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            ColumnLayout
            {
                id: tcpTableResultColumnLayoutId
                objectName: "tcpTableResultColumnLayout"
            }
        }
    }
}
