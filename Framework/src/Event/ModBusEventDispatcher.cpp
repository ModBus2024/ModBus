#include<Event/ModBusEventDispatcher.h>

IModBusEventDispatcher::IModBusEventDispatcher() :
	m_eventCommands(),
	m_playingCommands()
{

}

ModBusEventDispatcher::ModBusEventDispatcher() :
	IModBusEventDispatcher()
{

}

bool ModBusEventDispatcher::onInitialize()
{
	// Do nothing at this moment.	
	return true;
}

void ModBusEventDispatcher::onFinalize()
{

}

void ModBusEventDispatcher::addEvent(const ecReceiverId& _receiverId, ModBusEventBase* _event, const ecEventRun& _eventRun/*=ecEventRun::AddBack*/)
{
	if (!_event)
	{
		qDebug() << "[Added event failed] Event is NULL!";
		return;
	}
	
	if (ecEventRun::AddBack == _eventRun)
	{
		m_lock.lock();
		m_eventCommands.emplace_back(EventCommand(_receiverId, _event));
		m_lock.unlock();
	}
	else if (ecEventRun::AddFront == _eventRun)
	{
		m_lock.lock();
		m_eventCommands.emplace_front(EventCommand(_receiverId, _event));
		m_lock.unlock();
	}
	else if (ecEventRun::RunNow == _eventRun)
	{
		m_lock.lock();
		m_eventCommands.emplace_back(EventCommand(_receiverId, _event));
		m_lock.unlock();
		this->dispatchEvent();
	}
	else if (ecEventRun::SingleShot == _eventRun)
	{
		m_lock.lock();
		m_eventCommands.emplace_back(EventCommand(_receiverId, _event));
		m_lock.unlock();

		std::list<IModBusEventReceiver*> receivers;
		ModBusEventHandler::getInstance()->getReceivers(_receiverId, receivers);
		
		if (!receivers.empty())
		{
			for (auto receiver : receivers)
			{
				receiver->dispatchEvent(_event);
			}
		}
		else
		{
			std::stringstream ss;
			ss << "There is no receivers match receiverId " << convertReceiverIdToString(_receiverId) << " !\n";
			qDebug() << ss.str();
		}

		MOD_FREE_MEMORY(_event)
		MOD_FREE_MEMORY_ARR(receivers)
		receivers.clear();
		std::list<IModBusEventReceiver*>().swap(receivers);
	}
	else
	{
		qDebug() << "[Added event failed] EventRun is not supported!";
		MOD_FREE_MEMORY(_event);
	}
}

void ModBusEventDispatcher::dispatchEvent()
{
	std::list<EventCommand> eventCommands;
	if (!m_eventCommands.empty())
	{
		std::lock_guard<std::mutex> lock(m_lock);
		eventCommands.assign(m_eventCommands.begin(), m_eventCommands.end());
		m_playingCommands.assign(m_eventCommands.begin(), m_eventCommands.end());
		m_eventCommands.clear();
		std::list<EventCommand>().swap(m_eventCommands);
	}

	std::list<IModBusEventReceiver*> receivers;

	for (auto eventCommand : eventCommands)
	{
		if (!eventCommand.m_event)
		{
			qDebug() << "Event is NULL!";
			continue;
		}

		std::list<IModBusEventReceiver*> receivers;
		ModBusEventHandler::getInstance()->getReceivers(eventCommand.m_receiverId, receivers);
		
		if (!receivers.empty())
		{
			for (auto receiver : receivers)
			{
				receiver->dispatchEvent(eventCommand.m_event);
			}
		}
		else
		{
			std::stringstream ss;
			ss << "There is no receivers match receiverId " << convertReceiverIdToString(eventCommand.m_receiverId) << " !\n";
			qDebug() << ss.str();
		}
		MOD_FREE_MEMORY(eventCommand.m_event)
	}
}

void ModBusEventDispatcher::clearEvent()
{
	std::lock_guard<std::mutex> lock(m_lock);
	if (!m_eventCommands.empty())
	{
		for (auto eventCommand : m_eventCommands)
		{
			MOD_FREE_MEMORY(eventCommand.m_event);
		}
		m_eventCommands.clear();
		std::list<EventCommand>().swap(m_eventCommands);
	}

	if (!m_playingCommands.empty())
	{
		for (auto playingCommand : m_playingCommands)
		{
			MOD_FREE_MEMORY(playingCommand.m_event);
		}
		m_playingCommands.clear();
		std::list<EventCommand>().swap(m_playingCommands);
	}
}
