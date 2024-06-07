#include<ModBus.h>
#include<Core/ModBusWin64Application.h>
#include<Core/ModBusWin64Screen.h>
#include<Timer/ModBusTimer.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Common/ModBusEnumDeclare.h>
#include<Common/ModBusDef.h>
#include<Common/SharedData.h>

ModBusWin64Application::ModBusWin64Application(int _argc, char** _argv) :
	ModBusApplication(_argc, _argv)
{

}

bool ModBusWin64Application::onInitialize()
{
	// Init everythings here ...
	qDebug() << "Running main application initialize";

	if (!ModBusEnumDeclare::getInstance()->onInitialize())
	{
		qDebug() << "Failed to init Enum declare!";
		return false;
	}

	if (!ModBusEventHandler::getInstance()->onInitialize())
	{
		qDebug() << "Failed to init event handler!";
		return false;
	}

	g_ModBusCreator->createScreen();

	if (g_pScreen)
	{
		if (!g_pScreen->onInitialize())
		{
			qDebug() << "Failed to init ModBus Screen!";
			return false;
		}
	}

	if (!this->onInitializePlatform())
	{
		qDebug() << "Failed to init Platform!";
		return false;
	}

	return true;
}

bool ModBusWin64Application::onInitializePlatform()
{
	if (!createService())
	{
		qDebug() << "Failed to create Service!";
		return false;
	}
	return true;
}

void ModBusWin64Application::onFinalize()
{
	ModBusEventHandler::getInstance()->onFinalize();
	g_pScreen->onFinalize();
	g_ModBusCreator->destroyScreen();
}

void ModBusWin64Application::onUpdate()
{
	// Update Event Handler
	ModBusEventHandler::getInstance()->dispatchEvent();

	// Update screen
	g_pScreen->onUpdate();
}

void ModBusWin64Application::onRendering()
{
	// Rendering UI.
	qDebug() << "Updating UI...";
}

void ModBusWin64Application::mainLoop()
{
	if (ModBusSharedData::getInstance()->getTerminateProgramStatus())
	{
		this->quit();
	}
	onUpdate();
	onRendering();
}

int ModBusWin64Application::runMainLoop()
{
	ModBusTimer::getInstance()->m_timer.start(MODBUS_MAIN_DELAYTIME);
	return exec();
}

void ModBusWin64Application::keyPressEvent(QKeyEvent* event)
{
	switch (event->key())
	{
	case Qt::Key::Key_Escape:
		ModBusEventHandler::getInstance()->addEvent(ecReceiverId::Screen, new ModBusMethodEvent(ecMethodId::System_Quit));
		break;
	default:
		ModBusApplication::keyPressEvent(event);
		break;
	}
}