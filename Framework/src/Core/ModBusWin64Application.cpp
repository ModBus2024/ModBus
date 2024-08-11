#include<ModBus.h>
#include<Core/ModBusWin64Application.h>
#include<Core/ModBusWin64Screen.h>
#include<Timer/ModBusTimer.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Common/ModBusEnumDeclare.h>
#include<Common/ModBusDef.h>
#include<Common/SharedData.h>
#include<Common/ModBusLoggerDef.h>
#include<Helper/ModBusUIDrawHelper.h>

ModBusWin64Application::ModBusWin64Application(int _argc, char** _argv) :
	ModBusApplication(_argc, _argv)
{
	m_mainWindow = nullptr;
}

bool ModBusWin64Application::onInitialize()
{
	// Init everythings here ...
	if (!ModBusLogger::getInstance().initialize())
	{
		return false;
	}

	MODBUSLOG_INFO ("Running main application initialize");
	MODBUSLOG_ERROR("Running main application initialize");

	if (!ModBusEnumDeclare::getInstance()->onInitialize())
	{
		MODBUSLOG_ERROR ("Failed to init Enum declare!");
		return false;
	}

	if (!ModBusEventHandler::getInstance()->onInitialize())
	{
		MODBUSLOG_ERROR ("Failed to init event handler!");
		return false;
	}

	g_ModBusCreator->createScreen();

	if (g_pScreen)
	{
		if (!g_pScreen->onInitialize())
		{
			MODBUSLOG_ERROR ("Failed to init ModBus Screen!");
			return false;
		}
	}

	if (!this->onInitializePlatform())
	{
		MODBUSLOG_ERROR ("Failed to init Platform!");
		return false;
	}

	m_mainWindow = new ModBusMainWindow();
	m_mainWindow->resize(MAIN_WINDOW_WIDTH, MAIN_WINDOW_HEIGHT);
	if (!m_mainWindow->onInitialize())
	{
		MODBUSLOG_ERROR ("Failed to init main window!");
		return false;
	}

	return true;
}

bool ModBusWin64Application::onInitializePlatform()
{
	if (!createService())
	{
		MODBUSLOG_ERROR ("Failed to create Service!");
		return false;
	}

	if (!initService())
	{
		MODBUSLOG_ERROR ("Failed to init Service!");
		return false;
	}
	return true;
}

void ModBusWin64Application::onFinalizePlatform()
{
	destroyService();
}

void ModBusWin64Application::onFinalize()
{
	ModBusEventHandler::getInstance()->onFinalize();
	this->onFinalizePlatform();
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
	MODBUSLOG_INFO("Updating UI...");
	MODBUSLOG_ERROR("Running main application initialize");
	m_mainWindow->onUpdate();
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
	m_mainWindow->show();
	return exec();
}