#include<Core/ModBusScreen.h>
#include<Event/ModBusEventHandler.h>
#include<Core/ModBusMethod.h>

ModBusScreen::ModBusScreen(const SCREEN_SIZE& _size) :
	IModBusEventReceiver(ecReceiverId::Screen),
	m_nScreenSize (_size),
	m_pModBusMethod (nullptr)
	//m_pSceneController (nullptr),
	//m_pPopupController (nullptr),
	//m_bDisplayStatus (false),
	//m_bPlayingAnimation (false),
	//m_bCurrentLocalPopupState (false)
{
	
}
