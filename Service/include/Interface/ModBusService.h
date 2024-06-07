#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusEventReceiver.h>

class ModBusService : public IModBusEventReceiver
{
public:
	ModBusService() :
		IModBusEventReceiver(ecReceiverId::Service)
	{
		ModBusEventHandler::getInstance()->addReceiver(this);
	}
	virtual ~ModBusService()
	{
		ModBusEventHandler::getInstance()->removeReceiver(this);
	}
	MOD_FORCE_INLINE ecServiceType getServiceId() { return m_serviceId; }
	virtual bool onInitialize() = 0;
	virtual void onFinalize() = 0;
	virtual void update() = 0;
	virtual bool action(const int& _actionID, const int& _arg1 = -1) = 0;
	virtual void dispatchEvent(ModBusEventBase*) = 0;

protected:
	ecServiceType m_serviceId;
};