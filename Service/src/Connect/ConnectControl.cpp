#include<Connect/ConnectControl.h>
#include<Connect/ConnectEngine.h>
#include<Connect/ConnectData.h>
#include<Event/ModBusEventHandler.h>
#include <Common/ModBusLoggerDef.h>
#include<Common/SharedData.h>

ConnectControl::~ConnectControl()
{
	MOD_FREE_MEMORY(m_pEngine)
	MOD_FREE_MEMORY(m_pData)
}

bool ConnectControl::onInitialize()
{
	if (!m_pEngine)
	{
		m_pEngine = new ConnectEngine();
	}

	if (!m_pData)
	{
		m_pData = new ConnectData();
	}

	if (!m_pEngine->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init ConnectEngine!");
		return false;
	}

	if (!m_pData->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init ConnectData!");
		return false;
	}

	return true;
}

void ConnectControl::onFinalize()
{
	m_pEngine->onFinalize();
	m_pData->onFinalize();
}

void ConnectControl::onUpdate()
{

}

void ConnectControl::onConnectStatusChanged(const ModBusDeviceInfo& _deviceInfo, const bool& _status)
{
	std::cout << "[ConnectControl] Device: " << _deviceInfo.name
		<< " Status: " << (_status ? "Connected" : "Disconnected") << "\n";
}

void ConnectControl::onCreateConnectionResponse(const ModBusConnectionInfo& _connInfo)
{
	std::cout << "[ConnectControl] Connection Created. ID: " << _connInfo.id << "\n";
}
