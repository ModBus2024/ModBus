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
	virtual bool onInitialize() = 0;
	virtual void onFinalize() = 0;
	virtual void update() = 0;
	virtual void dispatchEvent(ModBusEventBase*) = 0;
};