#include<Connect/ConnectEngine.h>
#include<Event/ModBusEventHandler.h>
#include<Common/SharedData.h>

bool ConnectEngine::onInitialize()
{
	return true;
}

void ConnectEngine::onFinalize()
{

}

void ConnectEngine::onUpdate()
{
	// Nothing to do at this momment
}

bool ConnectEngine::registerListener(IConnectEngineListener* listener)
{
	if (listener) {
		m_listeners.push_back(listener);
		return true;
	}
	return false;
}

void ConnectEngine::onConnectStatusChanged(const EDeviceInfo& deviceInfo, const bool& status)
{
	std::cout << "Device " << deviceInfo.name << " status changed to: " << (status ? "connected" : "disconnected") << std::endl;
}

void ConnectEngine::onCreateConnectionResponse(const EConnectionInfo& connInfo)
{
	std::cout << "Connection created with ID: " << connInfo.id << std::endl;
}
