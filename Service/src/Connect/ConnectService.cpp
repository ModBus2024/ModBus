#include <Connect/ConnectService.h>
#include <Connect/ConnectControl.h>
#include <Common/ModBusLoggerDef.h>
#include <ModBusConnectType.h>

ConnectService::ConnectService() : ModBusService()
{
	m_pControl = nullptr;
	m_serviceId = ecServiceType::Connect;
}

ConnectService::~ConnectService()
{
	if (m_pControl)
	{
		delete m_pControl;
		m_pControl = nullptr;
	}
}

bool ConnectService::action(const int& _actionID, const int& _arg1)
{
	bool bRtn = false;
	ecConnectActionID actionID = static_cast<ecConnectActionID>(_actionID);

	/*
	switch (actionID)
	{
	case ecConnectActionID::Connect:
		m_pConnectControl->update();
		bRtn = true;
		break;
	default:
		break;
	}
	*/

	return bRtn;
}

bool ConnectService::onInitialize()
{
	if (!m_pControl)
	{
		m_pControl = new ConnectControl();
		if (!m_pControl)
		{
			MODBUSLOG_ERROR("Failed to create SystemControl!");
			return false;
		}
	}

	if (!m_pControl->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init SystemControl!");
		return false;
	}

	return true;
}

void ConnectService::onFinalize()
{
	m_pControl->onFinalize();
	if (m_pControl)
	{
		MOD_FREE_MEMORY(m_pControl)
	}
}

void ConnectService::update()
{
	// Nothing to do at this momment
}

void ConnectService::dispatchEvent(ModBusEventBase* _event)
{
	if (!_event || ecEventType::None == _event->getType())
	{
		MODBUSLOG_ERROR("Event is invalid!");
		return;
	}
}
