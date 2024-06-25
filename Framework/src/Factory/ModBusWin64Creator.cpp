#pragma once
#include<Factory/ModBusWin64Creator.h>
#include<Core/ModBusWin64Application.h>
#include<Core/ModBusWin64Screen.h>
#include<Core/ModBusMethod.h>

IModBusCreator* g_ModBusCreator = nullptr;
ModBusScreen* g_pScreen = nullptr;

IModBusCreator* createModBusCreator()
{
	if (!g_ModBusCreator)
	{
		g_ModBusCreator = new ModBusWin64Creator();
	}
	return g_ModBusCreator;
}

void destroyModBusCreator()
{
	if (g_ModBusCreator)
	{
		MOD_FREE_MEMORY(g_ModBusCreator);
	}
}

ModBusApplication* ModBusWin64Creator::createApplication(int _argc, char** _argv)
{
	if (!m_ModBusApp)
	{
		m_ModBusApp = new ModBusWin64Application(_argc, _argv);
	}

	return m_ModBusApp;
}

void ModBusWin64Creator::destroyApplication()
{
	MOD_FREE_MEMORY(m_ModBusApp);
}

void ModBusWin64Creator::createScreen()
{
	if (!g_pScreen)
	{
		g_pScreen = new ModBusWin64Screen(SCREEN_SIZE(1080, 720));
	}
}

void ModBusWin64Creator::destroyScreen()
{
	if (g_pScreen)
	{
		MOD_FREE_MEMORY(g_pScreen)
	}
}

ModBusMethod* ModBusWin64Creator::createModBusMethod()
{
	return new ModBusMethod();
}

void ModBusWin64Creator::destroyModBusMethod(ModBusMethod* _method)
{
	if (_method)
	{
		MOD_FREE_MEMORY(_method);
	}
}

IModBusExternalLogger* ModBusWin64Creator::createModBusExternalLogger()
{
	return nullptr;
}

void ModBusWin64Creator::destroyModBusExternalLogger(IModBusExternalLogger* _externalLogger)
{
	MOD_FREE_MEMORY(_externalLogger)
}

