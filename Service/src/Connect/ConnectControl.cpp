#include<Connect/ConnectControl.h>
#include<Connect/ConnectEngine.h>
#include<Connect/ConnectData.h>
#include<Event/ModBusEventHandler.h>
#include <Common/ModBusLoggerDef.h>
#include<Common/SharedData.h>

ConnectControl::~ConnectControl()
{
	MOD_FREE_MEMORY(m_pEngine);
	MOD_FREE_MEMORY(m_pData);
}

bool ConnectControl::onInitialize()
{
	if (!m_pEngine)
	{
		m_pEngine = new ConnectEngine();
		if (!m_pEngine)
		{
			MODBUSLOG_ERROR("Failed to create ConnectEngine!");
			return false;
		}
	}

	if (!m_pData)
	{
		m_pData = new ConnectData();
		if (!m_pData)
		{
			MODBUSLOG_ERROR("Failed to create ConnectData!");
			return false;
		}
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
	if (m_pEngine)
	{
		MOD_FREE_MEMORY(m_pEngine)
	}

	m_pData->onFinalize();
	if (m_pData)
	{
		MOD_FREE_MEMORY(m_pData)
	}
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
