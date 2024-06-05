#pragma once
#include<Factory/ModBusWin64Creator.h>
#include<Core/ModBusWin64Application.h>

IModBusCreator* g_ModBusCreator = nullptr;

IModBusCreator* createModBusCreator()
{
	if (!g_ModBusCreator)
	{
		g_ModBusCreator = new ModBusWin64Creator();
	}
	return g_ModBusCreator;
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
	m_ModBusApp->onFinalize();
	MOD_FREE_MEMORY(m_ModBusApp);
}
