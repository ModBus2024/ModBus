import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0
import Style 1.0

ModBusButton
{
    id: buttonLoadingId
    objectName: "buttonLoading"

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

            // Animation loading
            Item {
                width: 24
                height: 24

                // Spinner: chỉ xoay 1 hình
                Item {
                    id: spinner
                    anchors.centerIn: parent
                    width: 24
                    height: 24

                    Image {
                        id: quarterArc
                        source: "qrc:/Resource/Image/Icon/quarter1.png" // ảnh 1/4 hình tròn
                        anchors.centerIn: parent
                    }

                    RotationAnimator on rotation {
                        from: 0
                        to: 360
                        duration: 1000
                        loops: Animation.Infinite
                        easing.type: Easing.Linear
                    }
                }
            }

            // Label Loading
            ModBusLabel
            {
                id: labelLoadingId
                objectName: "labelTCPLoading"

                width: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Width))
                height: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Height))
                color: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Color)
                font.pixelSize: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontSize))
                font.weight: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.FontWeight))
                font.family: Style.modBusPoppinsFont.name
                text: "Loading..."
            }
        }
    }

    onTestStateChanged: (_newState) =>
                        {
                            switch(_newState)
                            {
                                case ModBusUIFormatHelper.DEFAULT:
                                {
                                    break
                                }

                                case ModBusUIFormatHelper.HOVER:
                                {
                                    break
                                }

                                case ModBusUIFormatHelper.PRESSED:
                                {
                                    break
                                }

                                case ModBusUIFormatHelper.LOADING:
                                {
                                    backgroundColor_Default = "#02C78C"
                                    break
                                }

                                case ModBusUIFormatHelper.DISABLE:
                                {
                                    bIsVisible = false
                                    updateState(ModBusUIFormatHelper.DISABLE)
                                    break
                                }

                                default:
                                break
                            }
                        }
}
