import QtQuick 2.9
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.3

ApplicationWindow
{
	id: mainAppId
	width: 1280
	height: 720
	visible: true
	title: qsTr("ModBus")

	Rectangle
	{
		id: mainWindow_CenterScreenId
		width: parent.width/2
		height: parent.height/2
		anchors.centerIn: parent
		color: "red"
	}
}