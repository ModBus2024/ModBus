#pragma once
#include<Core/pch.h>
#include<Event/ModBusEventReceiver.h>
#include<Event/ModBusEventHandler.h>

class MOD_API IModBusEventDispatcher
{
public:
	friend class  IModBusEventReceiver;
	struct EventCommand
	{
		ecReceiverId m_receiverId;
		ModBusEventBase* m_event;
		EventCommand(const ecReceiverId& _receiverId, ModBusEventBase* _event)
		{
			m_receiverId = _receiverId;
			m_event = _event;
		}
	};
	virtual ~IModBusEventDispatcher() = default;
	virtual bool onInitialize() = 0;
	virtual void onFinalize() = 0;
	virtual void clearEvent() = 0;
	virtual void addEvent(const ecReceiverId&, ModBusEventBase*) = 0;
	virtual void dispatchEvent() = 0;
	virtual bool checkEventList(const ecReceiverId&, const ecEventType&, const int&) = 0;

private:
	std::list<EventCommand> m_eventCommands;
	std::list<EventCommand> m_playingCommand;
	std::mutex m_lock;
};

class MOD_API ModBusEventDispatcher : public IModBusEventDispatcher
{
public:
	ModBusEventDispatcher() = default;
	virtual ~ModBusEventDispatcher() = default;

	virtual bool onInitialize() override;
	virtual void onFinalize() override;
	virtual void clearEvent() override;
	virtual void addEvent(const ecReceiverId&, ModBusEventBase*) override;
	virtual void dispatchEvent() override;
	virtual bool checkEventList(const ecReceiverId&, const ecEventType&, const int&) override;
};