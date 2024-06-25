#include<Event/ModBusEventHandler.h>
#include<Event/ModBusEventDispatcher.h>
#include <Common/ModBusLoggerDef.h>

std::string convertReceiverIdToString(const ecReceiverId& _receiverId)
{
	std::string result = "";
	switch ((int)_receiverId)
	{
	case (int)ecReceiverId::Service:
		result = "Service";
		break;
	case (int)ecReceiverId::Screen:
		result = "Screen";
		break;
	case (int)ecReceiverId::Scene:
		result = "Scene";
		break;
	default:
		MODBUSLOG_FATAL ("ReceiverId is None or not supported");
		break;
	}

	return result;
}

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
			MODBUSLOG_ERROR ("Failed to create dispatcher!");
			return false;
		}
	}

	if (!m_dispatcher->onInitialize())
	{
		MODBUSLOG_ERROR ("Failed to initialize dispatcher!");
		return false;
	}
	
	return true;
}

void ModBusEventHandler::onFinalize()
{
	if (!m_dispatcher)
	{
		MODBUSLOG_ERROR ("Dispatcher is NULL!");
		return;
	}

	m_receivers.clear();
	std::list<IModBusEventReceiver*>().swap(m_receivers);
	m_dispatcher->onFinalize();
	MOD_FREE_MEMORY(m_dispatcher)
}

void ModBusEventHandler::addEvent(const ecReceiverId& _receiverId, ModBusEventBase* _event, const ecEventRun& _eventRun)
{
	if (!m_dispatcher)
	{
		MODBUSLOG_ERROR ("Dispatcher is NULL!");
		return;
	}

	m_dispatcher->addEvent(_receiverId, _event, _eventRun);
}

void ModBusEventHandler::dispatchEvent()
{
	if (!m_dispatcher)
	{
		MODBUSLOG_ERROR ("Dispatcher is NULL!");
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
		MODBUSLOG_ERROR ("Dispatcher is NULL!");
		return;
	}

	m_dispatcher->clearEvent();
}

bool ModBusEventHandler::addReceiver(IModBusEventReceiver* _receiver)
{
	bool bRtn = false;
	if (!_receiver || ecReceiverId::None == _receiver->getRecevierId())
	{
		MODBUSLOG_ERROR ("Receiver is invalid!");
		return bRtn;
	}

	if (m_receivers.end() == std::find(m_receivers.begin(), m_receivers.end(), _receiver))
	{
		std::lock_guard<std::mutex> lock(m_eventLock);
		m_receivers.push_back(_receiver);
		bRtn = true;
	}
	else
	{
		MODBUSLOG_FATAL ("Receiver is already existed!");
	}
	return bRtn;
}

bool ModBusEventHandler::removeReceiver(IModBusEventReceiver* _receiver)
{
	std::lock_guard<std::mutex> lock(m_eventLock);
	if (m_receivers.end() != std::find(m_receivers.begin(), m_receivers.end(), _receiver))
	{
		m_receivers.remove(_receiver);
		return true;
	}

	MODBUSLOG_ERROR ("Recevier is not existed!");
	return false;
}
