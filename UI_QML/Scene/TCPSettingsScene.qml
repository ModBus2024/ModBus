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
            }

            RowLayout
            {
                id: tcpConfigurationRowLayoutId
                objectName: "tcpConfigurationRowLayout"

                spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                ColumnLayout
                {
                    id: tcpIPAddressColumnLayoutId
                    objectName: "tcpIPAddressColumnLayout"

                    spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
                    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    Layout.fillHeight: true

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
                    }

                    RowLayout
                    {
                        id: tcpIPAddressTextFieldRowLayoutId
                        objectName: "tcpIPAddressTextFieldRowLayout"

                        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
                        width: tcpIPAddressColumnLayoutId.width

                        ModBusTextField
                        {
                            numberTest: 192
                            Layout.fillHeight: true
                        }

                        ModBusTextField
                        {
                            numberTest: 168
                            Layout.fillHeight: true
                        }

                        ModBusTextField
                        {
                            numberTest: 0
                            Layout.fillHeight: true
                        }

                        ModBusTextField
                        {
                            numberTest: 7
                            Layout.fillHeight: true
                        }
                    }
                }

                RowLayout
                {
                    id: tcpPortSlaveWrapperRowLayoutId
                    objectName: "tcpPortSlaveWrapperRowLayout"

                    spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    ColumnLayout
                    {
                        id: tcpPortColumnLayoutId
                        objectName: "tcpPortColumnLayout"

                        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                        Layout.fillHeight: true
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
            }

            RowLayout
            {
                id: tcpConnectHandlerRowLayoutId
                objectName: "tcpConnectHandlerRowLayout"

                z: 20
                spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                ColumnLayout
                {
                    id: tcpUpdateModeColumnLayoutId
                    objectName: "tcpUpdateModeColumnLayout"

                    spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
                    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    Layout.fillHeight: true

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
                    }

                    ModBusDropdown
                    {
                        id: modBusDropDownId
                        sModeUpdate: "Manually"

                        width: tcpUpdateModeColumnLayoutId.width
                        Layout.fillHeight: true

                        MouseArea
                        {
                            anchors.fill: parent
                            onClicked:
                            {
                                parent.focus = !parent.focus
                            }
                        }
                    }
                }

                ConnectButton
                {
                    // currentState: ModBusUIFormatHelper.CONNECT_DEFAULT
                    backgroundColor_Default: "#005642"
                    sIconName: "iconTCPWifi"
                    sLabelText: "labelTCPConnect"
                }
            }

            Rectangle
            {
                height: 24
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

            ColumnLayout
            {
                id: tcpTableResultColumnLayoutId
                objectName: "tcpTableResultColumnLayout"

                spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

                Rectangle
                {
                    id: tcpTitleUpdateExportTableResultRectId
                    objectName: "tcpTitleUpdateExportTableResultRect"

                    color: "transparent"
                    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                    Layout.fillWidth: true

                    ModBusLabel
                    {
                        id: labelTCPTitleTableResultId
                        objectName: "labelTCPTitleTableResult"

                        anchors.left: parent.left
                        anchors.verticalCenter: parent.verticalCenter
                        color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                        font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                        font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                        font.family: Style.modBusPoppinsFont.name
                        text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)
                    }

                    RowLayout
                    {
                        id: tcpUpdateExportRowLayoutId
                        objectName: "tcpUpdateExportRowLayout"

                        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter

                        UpdateValueButton
                        {
                            sLabelText: "labelTCPUpdateTableResult"
                        }

                        // Export Button
                        ModBusButton
                        {
                            id: tcpExportButtonId
                            objectName: "tcpExportButton"

                            width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                            height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                            anchors
                            {
                                top: parent.top
                                bottom: parent.bottom
                            }
                            Layout.fillWidth: true
                            Layout.fillHeight: true

                            // Set default properties
                            backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
                            bHaveBackground: true
                            bHoverEnabled: false
                            mouseAreaZ: 100
                        }
                    }
                }

                Rectangle
                {
                    id: containerTableResultRectId
                    objectName: "containerTableResultRect"

                    color: "transparent"
                    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                    Layout.fillWidth: true

                    ListModel
                    {
                        id: resultModel

                        Component.onCompleted:
                        {
                            append
                                    ({
                                         address: "Address",
                                         name: "Name",  // Chỉnh lại đúng yêu cầu
                                         value: "Value",
                                         isHeader: true
                                     })

                            for (let i = 1; i <= 20; i++)
                            {
                                append
                                        ({
                                             address: "0x" + i.toString(16).padStart(2, "0").toUpperCase(),
                                             name: "Device_" + i,
                                             value: (Math.random() * 100).toFixed(1),
                                             isHeader: false
                                         })
                            }
                        }
                    }

                    ListView
                    {
                        anchors.fill: parent
                        model: resultModel
                        spacing: 12
                        clip: true

                        delegate: Rectangle
                        {
                            width: parent.width
                            height: 20
                            color: "transparent"

                            ModBusLabel
                            {
                                objectName: "labeltitleAddress"

                                anchors.fill: parent

                                color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                                font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                                font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                                font.family: Style.modBusPoppinsFont.name
                                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                                wrapMode: Text.WordWrap
                                elide: Text.ElideRight
                                // textFormat: Text.PlainText
                                text:
                                {
                                    // Tạo chuỗi thẳng hàng nhờ font chữ cố định độ rộng
                                    let col1 = model.address.toString().padEnd(10, " ");
                                    let col2 = model.name.toString().padEnd(16, " ");
                                    let col3 = model.value.toString().padEnd(6, " ");
                                    return `${col1}${col2}${col3}`;
                                }
                            }
                        }

                        Item {
                            id: testSpacing12
                        }
                    }
                }
            }
        }
    }
}
