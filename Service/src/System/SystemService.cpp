#include<System/SystemService.h>
#include<System/SystemControl.h>
#include<Common/SharedData.h>
#include <Common/ModBusLoggerDef.h>

SystemService::SystemService() :
	ModBusService()
{
	m_pSystemControl = nullptr;
	m_serviceId = ecServiceType::System;
}

SystemService::~SystemService()
{
	if (m_pSystemControl)
	{
		delete m_pSystemControl;
		m_pSystemControl = nullptr;
	}
}

bool SystemService::action(const int& _actionID, const int& _arg1)
{
	bool bRtn = false;
	ecSystemActionID actionID = static_cast<ecSystemActionID>(_actionID);

	switch (actionID)
	{
	case ecSystemActionID::Quit:
		m_pSystemControl->shutDown();
		bRtn = true;
		break;
	default:
		break;
	}

	return bRtn;
}

bool SystemService::onInitialize()
{
	if (!m_pSystemControl)
	{
		m_pSystemControl = new SystemControl();
		if (!m_pSystemControl)
		{
			MODBUSLOG_ERROR("Failed to create SystemControl!");
			return false;
		}
	}

	if (!m_pSystemControl->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init SystemControl!");
		return false;
	}

	return true;
}


void SystemService::onFinalize()
{
	if (m_pSystemControl)
	{
		MOD_FREE_MEMORY(m_pSystemControl)
	}
}

void SystemService::update()
{
	// Nothing to do at this momment
}

void SystemService::dispatchEvent(ModBusEventBase* _event)
{
	if (!_event || ecEventType::None == _event->getType())
	{
		MODBUSLOG_ERROR("Event is invalid!");
		return;
	}
}


