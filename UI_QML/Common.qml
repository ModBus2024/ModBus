pragma Singleton
import QtQuick 2.15
import ModBus.FormatHelper 1.0

/*
    This QML module provide all common functions
*/
QtObject {
    // AdjustSize of child components base on their margins inside a Layout
    function adjustSize(_parent, _target, _padding)
    {
        console.log("--Adjust Size--")
        console.log("--Adjust Size-- parent: %s", _parent.objectName)
        console.log("--Adjust Size-- parent's Width: ", _parent.width)
        console.log("--Adjust Size-- parent's Height: ", _parent.height)
        console.log("--Adjust Size-- target: %s", _target.objectName)
        console.log("--Adjust Size-- target's Width: ", _target.width)
        console.log("--Adjust Size-- target's Height: ", _target.height)
        console.log("--Adjust Size-- PaddingTop: ", _padding[ModBusUIFormatHelper.TOP_PADDING])
        console.log("--Adjust Size-- PaddingLeft: ", _padding[ModBusUIFormatHelper.LEFT_PADDING])
        console.log("--Adjust Size-- PaddingBottom: ", _padding[ModBusUIFormatHelper.BOTTOM_PADDING])
        console.log("--Adjust Size-- PaddingRight: ", _padding[ModBusUIFormatHelper.RIGHT_PADDING])

        _target.width = _parent.width - (_padding[ModBusUIFormatHelper.LEFT_PADDING] + _padding[ModBusUIFormatHelper.RIGHT_PADDING])
        _target.height = _parent.height - (_padding[ModBusUIFormatHelper.TOP_PADDING] + _padding[ModBusUIFormatHelper.BOTTOM_PADDING])

        console.log("--Adjust Size-- target's Width Result: ", _target.width)
        console.log("--Adjust Size-- target's Height Result: ", _target.height)
    }
}
