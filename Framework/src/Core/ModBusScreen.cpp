#include<Core/ModBusScreen.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Factory/ModBusCreator.h>

ModBusScreen::ModBusScreen(const SCREEN_SIZE& _size) :
	IModBusEventReceiver(ecReceiverId::Screen),
	m_nScreenSize (_size),
	m_pModBusMethod (nullptr)
	//m_pSceneController (nullptr),
	//m_pPopupController (nullptr),
	//m_pTabMenu (nullptr),
	//m_bDisplayStatus (false),
	//m_bPlayingAnimation (false),
	//m_bCurrentLocalPopupState (false)
{
	
}

bool ModBusScreen::onInitialize(ModBusSceneController* _externalSceneController)
{
	if (!ModBusEventHandler::getInstance()->addReceiver(this))
	{
		qDebug() << "Failed to register ModBusScreen to receiver list";
		return false;
	}

	m_pModBusMethod = g_ModBusCreator->createModBusMethod();

	if (m_pModBusMethod)
	{
		/*
			Init ModBusMethod here	
		*/
	}
	else
	{
		qDebug() << "Failed to create ModBusMethod!";
		return false;
	}

	return true;
}

void ModBusScreen::onFinalize()
{
	if (!ModBusEventHandler::getInstance()->removeReceiver(this))
	{
		qDebug() << "Failed to unregister ModBusScreen from receiver list!";
	}
	if (!m_pModBusMethod)
	{
		//Call ModBusMethod::onFinalize() method here
		g_ModBusCreator->destroyModBusMethod(m_pModBusMethod);
	}
}

SCREEN_SIZE ModBusScreen::getScreenSize()
{
	return m_nScreenSize;
}

void ModBusScreen::dispatchEvent(ModBusEventBase* _event)
{
	if (!_event || ecEventType::None == _event->getType())
	{
		qDebug() << "Event is invalid";
		return;
	}

	//switch (_event->getType())
	//{
	//case ecEventType::Method:
	//		ModBusMethodEvent* pMethodEvent = dynamic_cast<ModBusMethodEvent*>(_event);
	//		if (pMethodEvent)
	//		{
	//			dispatcheMethodEvent(pMethodEvent);
	//		}
	//		else
	//		{
	//			qDebug() << "Failed to get ModBusMethodEvent!";
	//			return;
	//		}
	//	break;
	//default:
	//	break;
	//}
}

void ModBusScreen::dispatcheMethodEvent(ModBusMethodEvent* _methodEvent)
{
	
}