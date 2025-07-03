import QtQuick 2.15
import QtQuick.Controls 2.9
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

Rectangle
{
    id: root

    property bool periodFieldVisible: false
    property int nCurrentReadMode: ModBusUIFormatHelper.READMODE_MANUALLY
    color: Style.background_mainScreen
    radius: 4
    border
    {
        color: "#D1D1D1"
        width: 0.2
        pixelAligned: true
    }

    RowLayout
    {
        id: textFieldUpdateModeRowLayoutId
        objectName: "textFieldUpdateModeRowLayout"

        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
        anchors.fill: parent

        TextField
        {
            id: timePeriodTextFieldId
            objectName: "textFieldPeriodTime"

            placeholderText: qsTr("Input a period time")
            placeholderTextColor: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)

            background: Rectangle
            {
                color: "transparent"
                border.width: 0
            }

            color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
            font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
            font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
            font.family: Style.modBusPoppinsFont.name
            font.styleName: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontStyle)
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter

            // Center vertical by 8 pixels
            Layout.topMargin: 8
            Layout.bottomMargin: 8
            opacity: periodFieldVisible
            enabled: periodFieldVisible
        }

        UpdateValueButton
        {
            id: startReadDataButtonId
            objectName: "buttonTCPUpdateTableResult"
            sLabelObjectName: "labelTCPStartTableResult"

            // Center vertical by 8 pixels
            Layout.topMargin: 8
            Layout.bottomMargin: 8

            Layout.fillWidth: true
            Layout.fillHeight: true
        }
    }

    /* Functions */
    function handleReadModeChanged(_mode : int)
    {
        console.log("Read Mode Changed received in ModBusReadValueController! Change from ", nCurrentReadMode, " to ", _mode)
        var bChangeResult = false
        periodFieldVisible = (_mode === ModBusUIFormatHelper.READMODE_PERIOD)
        root.color = (periodFieldVisible) ? Style.fontColor : Style.background_mainScreen
        startReadDataButtonId.handleReadModeChanged(_mode)
    }

    // API get State Changing available Status
    function checkStateChangingStatus()
    {
        return startReadDataButtonId.checkStateChangingStatus()
    }
}
