pragma Singleton

import QtQuick 2.15

QtObject {
    readonly property color background_bar: "#121212"
    readonly property color background_bar_hoverColor: "#292929"
    readonly property color background_mainScreen: "#F6F6F6"
    readonly property color fontColor: "#FFFFFF"
    readonly property color fontColor_UnFocus: "#D1D1D1"
    readonly property color baseColor: systemPalette.windowText
    readonly property color styleColor: "#005642"
    readonly property color grayColor: "#7C7C7C"
    readonly property color disableColor: "#888888"
    readonly property color connectMethodColor: "#02C78C"

    property int left: 0
    property int right: 1
    property int alternate: 2

    // Font-Size
    readonly property int fontsize1: 64
    readonly property int fontsize2: 26
    readonly property int fontsize3: 24
    readonly property int fontsize4: 22
    readonly property int fontsize5: 20
    readonly property int fontsize6: 18
    readonly property int fontsize7: 14
    readonly property int fontsizeDefault: 16

    readonly property var systemPalette: SystemPalette {
        colorGroup: SystemPalette.Active
    }

    readonly property var modBusPoppinsFont: FontLoader {
        source: "qrc:/Resource/Fonts/Poppins-Regular.ttf"
    }
}
