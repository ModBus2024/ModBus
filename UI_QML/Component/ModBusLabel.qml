import QtQuick 2.15
import QtQuick.Controls 2.5
import Style 1.0

Label {
    property bool isBold: false
    property bool isStyle: false
    property string sFontSource: ""
    clip: true
    visible: true
    font.bold: isBold ? Font.Bold : Font.Normal
    wrapMode: Text.WrapAtWordBoundaryOrAnywhere
}
