#pragma once
#include<Core/pch.h>
#include<Event/ModBusEventBase.h>
#include<Common/ModBusDef.h>

class IModBusEventReceiver;
class IModBusEventDispatcher;
class MOD_API ModBusEventHandler
{
public:
	static ModBusEventHandler* getInstance();
	virtual ~ModBusEventHandler() = default;
	virtual bool onInitialize();
	virtual void onFinalize();
	virtual void addEvent(const ecReceiverId&, ModBusEventBase*, const ecEventRun& _eventRun = ecEventRun::AddBack);
	virtual void dispatchEvent();
	virtual void clearEvent();
	virtual void getReceivers(const ecReceiverId&, std::list<IModBusEventReceiver*>&);
	virtual bool addReceiver(IModBusEventReceiver*);
	virtual bool removeReceiver(IModBusEventReceiver*);

private:
	ModBusEventHandler();
	static ModBusEventHandler* m_instance;
	IModBusEventDispatcher* m_dispatcher;
	std::list<IModBusEventReceiver*>  m_receivers;
	std::mutex m_eventLock;
};