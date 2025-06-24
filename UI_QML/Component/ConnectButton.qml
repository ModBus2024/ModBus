import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ModBusButton
{
    id: buttonConnectId
    objectName: "buttonConnect"

    property string sIconName: ""
    property string sLabelText: ""
    property bool bIsLoadingState: false
    property string sDots: ""
    property int nDotCount: 0

    bHaveBackground: false
    bHoverEnabled: true
    mouseAreaZ: 100

    width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
    height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
    color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
    anchors.bottom: parent.bottom
    radius: 20

    Rectangle
    {
        id: contentButtonContainerRectId
        objectName: "contentButtonContainerRect"

        width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
        height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
        color: "transparent"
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

        RowLayout
        {
            id: contentButtonRowLayoutId
            objectName: "contentButtonRowLayout"

            spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter

            // Icon
            ModBusIcon
            {
                id: iconId
                objectName: "iconTCPWifi"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))

                Layout.alignment: Qt.AlignVCenter

                // Set default properties
                sIconSource: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            }

            // Animation loading
            Rectangle
            {
                id: spinerLoadingContainerRectId

                width: iconId.width
                height: iconId.height
                x: iconId.x
                y: iconId.y
                color: "#02C78C"
                visible: bIsLoadingState

                // Spinner: chỉ xoay 1 hình
                Rectangle
                {
                    id: spinnerLoadingRectId

                    anchors.centerIn: parent
                    width: parent.width
                    height: parent.height
                    color: "#02C78C"

                    Image
                    {
                        id: quarterArc
                        source: "qrc:/Resource/Image/Icon/quarter1.png" // ảnh 1/4 hình tròn
                        anchors.centerIn: parent
                    }

                    RotationAnimator on rotation
                    {
                        from: 0
                        to: 360
                        duration: 1000
                        loops: Animation.Infinite
                        easing.type: Easing.Linear
                    }
                }
            }

            Timer
            {
                id: dotTimerId

                interval: 400
                repeat: true
                running: bIsLoadingState
                onTriggered:
                {
                    nDotCount = (nDotCount + 1) % 4
                    sDots = ".".repeat(nDotCount)
                    labelTCPConnectId.text = "Loading" + buttonConnectId.sDots
                }

                // Khi timer ngừng, reset dấu chấm
                onRunningChanged:
                {
                    if (!running)
                    {
                        sDots = ""
                        nDotCount = 0
                    }
                }
            }

            // Label Connect
            ModBusLabel
            {
                id: labelTCPConnectId
                objectName: "labelTCPConnect"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                font.family: Style.modBusPoppinsFont.name
                text: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Text)
            }
        }
    }

    onTestStateChanged: (_newState) =>
                        {
                            switch(_newState)
                            {
                                case ModBusUIFormatHelper.CONNECT_DEFAULT:
                                {
                                    // backgroundColor_Default = "#005642"
                                    setBackgroundColor("#005642")
                                    iconId.visible = true
                                    labelTCPConnectId.text = "Connect"
                                    bIsLoadingState = false
                                    break
                                }

                                case ModBusUIFormatHelper.CONNECT_HOVER:
                                {
                                    // backgroundColor_Hover = "#02C78C"
                                    // iconId.visible = true
                                    // labelTCPConnectId.text = "Connect"
                                    // bIsLoadingState = false
                                    setBackgroundColor("#02C78C")
                                    break
                                }

                                case ModBusUIFormatHelper.CONNECT_LOADING:
                                {
                                    // backgroundColor_Default = "#02C78C"
                                    // backgroundColor_Hover = "#02C78C"
                                    setBackgroundColor("#02C78C")
                                    iconId.visible = false
                                    labelTCPConnectId.text = "Loading"
                                    bIsLoadingState = true
                                    break
                                }

                                case ModBusUIFormatHelper.DISCONNECT_DEFAULT:
                                {
                                    // backgroundColor_Default = "#A14040"
                                    setBackgroundColor("#A14040")
                                    iconId.visible = true
                                    labelTCPConnectId.text = "Disconnect"
                                    bIsLoadingState = false
                                    break
                                }

                                case ModBusUIFormatHelper.DISCONNECT_HOVER:
                                {
                                    // backgroundColor_Hover = "#CE7575"
                                    // iconId.visible = true
                                    // labelTCPConnectId.text = "Disconnect"
                                    // bIsLoadingState = false
                                    setBackgroundColor("#CE7575")
                                    break
                                }

                                default:
                                break
                            }
                        }

    // Override
    function handleHovered(_bIsEntered: Boolean)
    {
        if (currentState != ModBusUIFormatHelper.CONNECT_LOADING)
        {
            console.log("Hovered on button: %s, Entered: %s", objectName, (_bIsEntered) ? "Enterd" : "Exited");
            console.log("Current State: %d", currentState);
            var state = (_bIsEntered) ? ModBusUIFormatHelper.CONNECT_HOVER : ModBusUIFormatHelper.CONNECT_DEFAULT;
            updateState(state);
        }
    }

    function handleClicked() {
        console.log("Clicked on button: %s", objectName);
        var state = (currentState == ModBusUIFormatHelper.CONNECT_LOADING) ? ModBusUIFormatHelper.CONNECT_DEFAULT : ModBusUIFormatHelper.CONNECT_LOADING;
        updateState(state);
    }
}
