import QtQuick 2.15
import QtQuick.Layouts 1.3
import ModBus.FormatHelper 1.0

Rectangle
{
    id: root

    color: "transparent"

    ColumnLayout
    {
        id: spinBoxColumnLayoutId
        objectName: "spinBoxColumnLayout"

        anchors.fill: parent

        spacing: parseFloat(FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Spacing))

        // Up Button
        ModBusButton
        {
            id: spinBoxButtonUpId
            objectName: "spinBoxButtonUp"

            Layout.fillWidth: true
            Layout.fillHeight: true

            // Set default properties
            backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            bHaveBackground: true
            bHoverEnabled: false
        }

        // Down Button
        ModBusButton
        {
            id: spinBoxButtonDownId
            objectName: "spinBoxButtonDown"

            Layout.fillWidth: true
            Layout.fillHeight: true

            // Set default properties
            backgroundSource_Default: FormatHelper.getProperty(objectName, ModBusUIFormatHelper.Source)
            bHaveBackground: true
            bHoverEnabled: false
        }
    }
}
