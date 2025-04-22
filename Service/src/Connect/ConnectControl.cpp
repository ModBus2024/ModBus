#include<Connect/ConnectControl.h>
#include<Event/ModBusEventHandler.h>
#include<Common/SharedData.h>


bool ConnectControl::onInitialize()
{
	return true;
}

void ConnectControl::onFinalize()
{

}

void ConnectControl::onUpdate()
{

}

void ConnectControl::onConnectStatusChanged(const ModBusDeviceInfo& deviceInfo, const bool& status)
{
	std::cout << "[ConnectControl] Device: " << deviceInfo.name
		<< " Status: " << (status ? "Connected" : "Disconnected") << "\n";
}

void ConnectControl::onCreateConnectionResponse(const ModBusConnectionInfo& connInfo)
{
	std::cout << "[ConnectControl] Connection Created. ID: " << connInfo.id << "\n";
}
