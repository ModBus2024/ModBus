pragma Singleton

import QtQuick 2.15
QtObject {
    readonly property color background_bar: "#121212"
    readonly property color background_mainScreen: "#F6F6F6"
    readonly property color fontColor: "#FFFFFF"
    readonly property color baseColor: systemPalette.windowText
    readonly property color styleColor: "#005642"
    readonly property color grayColor: "#7C7C7C"
    readonly property color disableColor: "#888888"
    readonly property color connectMethodColor: "#02C78C"

    property int left : 0
    property int right : 1
    property int alternate : 2

    readonly property int h1: 28
    readonly property int h2: 26
    readonly property int h3: 24
    readonly property int h4: 22
    readonly property int h5: 20
    readonly property int h6: 18
    readonly property int paragraph : 16

    readonly property var systemPalette: SystemPalette { colorGroup: SystemPalette.Active }
}
