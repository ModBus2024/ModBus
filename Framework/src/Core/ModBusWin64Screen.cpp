#include<Core/ModBusWin64Screen.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Factory/ModBusCreator.h>
#include<Core/ModBusMethod.h>

ModBusWin64Screen::ModBusWin64Screen(const SCREEN_SIZE& _size) :
	ModBusScreen(_size)
{
	
}

bool ModBusWin64Screen::onInitialize(ModBusSceneController* _externalSceneController)
{
	if (!ModBusEventHandler::getInstance()->addReceiver(this))
	{
		qDebug() << "Failed to register ModBusScreen to receiver list";
		return false;
	}

	m_pModBusMethod = g_ModBusCreator->createModBusMethod();

	if (m_pModBusMethod)
	{
		if (!m_pModBusMethod->onInitialize())
		{
			qDebug() << "Failed to init ModBusMethod!";
			return false;
		}
	}
	else
	{
		qDebug() << "Failed to create ModBusMethod!";
		return false;
	}

	return true;
}

void ModBusWin64Screen::onFinalize()
{
	if (!ModBusEventHandler::getInstance()->removeReceiver(this))
	{
		qDebug() << "Failed to unregister ModBusScreen from receiver list!";
	}
	if (!m_pModBusMethod)
	{
		m_pModBusMethod->onFinalize();
		g_ModBusCreator->destroyModBusMethod(m_pModBusMethod);
	}
}

SCREEN_SIZE ModBusWin64Screen::getScreenSize()
{
	return m_nScreenSize;
}

void ModBusWin64Screen::onUpdate()
{
	// Nothing to do at this moment
}

void ModBusWin64Screen::dispatchEvent(ModBusEventBase* _event)
{
	if (!_event || ecEventType::None == _event->getType())
	{
		qDebug() << "Event is invalid";
		return;
	}

	switch (_event->getType())
	{
	case ecEventType::Method:
			ModBusMethodEvent* pMethodEvent = dynamic_cast<ModBusMethodEvent*>(_event);
			if (pMethodEvent)
			{
				dispatchMethodEvent(pMethodEvent);
			}
			else
			{
				qDebug() << "Failed to get ModBusMethodEvent!";
				return;
			}
		break;
	}
}

void ModBusWin64Screen::dispatchMethodEvent(ModBusMethodEvent* _methodEvent)
{
	if (_methodEvent)
	{
		m_pModBusMethod->runMethod(_methodEvent->m_methodId, _methodEvent->m_objectName, _methodEvent->m_keyword, _methodEvent->m_arg1, _methodEvent->m_arg2);
	}
	else
	{
		qDebug() << "MethodEvent is invalid!";
	}
}
