#include<Event/ModBusEventHandler.h>
#include<Event/ModBusEventDispatcher.h>

ModBusEventHandler* ModBusEventHandler::m_instance = nullptr;

ModBusEventHandler::ModBusEventHandler()
{
	m_dispatcher = nullptr;
}

ModBusEventHandler* ModBusEventHandler::getInstance()
{
	if (!m_instance)
	{
		m_instance = new ModBusEventHandler();
	}
	return m_instance;
}

bool ModBusEventHandler::onInitialize()
{
	if (!m_dispatcher)
	{
		m_dispatcher = new ModBusEventDispatcher();
		if (!m_dispatcher)
		{
			qDebug() << "Failed to create dispatcher!";
			return false;
		}
	}

	if (!m_dispatcher->onInitialize())
	{
		qDebug() << "Failed to initialize dispatcher!";
		return false;
	}
}

void ModBusEventHandler::onFinalize()
{
	if (!m_dispatcher)
	{
		qDebug() << "Dispatcher is NULL!";
		return;
	}

	m_dispatcher->onFinalize();
	MOD_FREE_MEMORY(m_dispatcher)
}

void ModBusEventHandler::addEvent(const ecReceiverId& _receiverId, ModBusEventBase* _event, const ecEventRun& _eventRun)
{
	if (!m_dispatcher)
	{
		qDebug() << "Dispatcher is NULL!";
		return;
	}

	m_dispatcher->addEvent(_receiverId, _event, _eventRun);
}

void ModBusEventHandler::dispatchEvent()
{
	if (!m_dispatcher)
	{
		qDebug() << "Dispatcher is NULL!";
		return;
	}

	m_dispatcher->dispatchEvent();
}

void ModBusEventHandler::getReceivers(const ecReceiverId& _receiverId, std::list<IModBusEventReceiver*>& _listReceiver)
{
	std::lock_guard<std::mutex> lock(m_eventLock);
	for (auto receiver : m_receivers)
	{
		if (_receiverId == receiver->getRecevierId())
		{
			_listReceiver.push_back(receiver);
		}
	}
}

void ModBusEventHandler::clearEvent()
{
	if (!m_dispatcher)
	{
		qDebug() << "Dispatcher is NULL!";
		return;
	}

	m_dispatcher->clearEvent();
}

bool ModBusEventHandler::addReceiver(IModBusEventReceiver* _receiver)
{
	if (!_receiver)
	{
		qDebug() << "Receiver is NULL!";
		return false;
	}

	std::lock_guard<std::mutex> lock(m_eventLock);
	m_receivers.push_back(_receiver);
}