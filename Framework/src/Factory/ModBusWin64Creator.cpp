#pragma once
#include<Factory/ModBusWin64Creator.h>
#include<Core/ModBusWin64Application.h>

ModBusApplication* ModBusWin64Creator::createApplication()
{
	return new ModBusWin64Application();
}

void ModBusWin64Creator::destroyApplication()
{
	if (g_ModBusApp)
	{
		delete g_ModBusApp;
		g_ModBusApp = nullptr;
	}
}
