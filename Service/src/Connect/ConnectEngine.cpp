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

bool ConnectEngine::registerListener(IConnectEngineListener* _listener)
{
	bool bRtn = false
	if(!_listener)
	{
		MODBUSLOG_ERROR("Listener is invalid!");
		return bRtn;
	}
	if(m_listeners.end() == std::find(m_listeners.begin(), m_listeners.end(), _listener))
	{
		std::lock_guard<std::mutex> lock(m_eventLock);
		m_listeners.push_back(_listener);
		bRtn = true;
	}
	else
	{
		MODBUSLOG_WARNING("Listener has already existed!");
	}
	return bRtn;
}

void ConnectEngine::onConnectStatusChanged(const EDeviceInfo& _deviceInfo, const bool& _status)
{
	// std::cout << "Device " << _deviceInfo.name << " status changed to: " << (_status ? "connected" : "disconnected") << std::endl;
	MODBUSLOG_INFO("Device ",_deviceInfo.name, " status changed to: ", (_status ? "connected" : "disconnected"));

}

void ConnectEngine::onCreateConnectionResponse(const EConnectionInfo& _connInfo)
{
	std::cout << "Connection created with ID: " << _connInfo.id << std::endl;
	MODBUSLOG_INFO("Connection created with ID: ", _connInfo.id, std::endl);
}
