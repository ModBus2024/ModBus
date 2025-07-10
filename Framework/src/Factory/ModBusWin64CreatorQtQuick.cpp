#pragma once
#include <Factory/ModBusWin64CreatorQtQuick.h>
#include <Core/ModBusWin64Application.h>
#include <Core/ModBusWin64Screen.h>
#include <Core/ModBusMethod.h>
#include <Common/ModBusDef.h>
#include <Common/ModBusLoggerDef.h>

IModBusCreator* g_ModBusCreator = nullptr;
ModBusScreen* g_pScreen = nullptr;

IModBusCreator* createModBusCreator()
{
	if (!g_ModBusCreator)
	{
		g_ModBusCreator = new ModBusWin64CreatorQtQuick();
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

ModBusApplication* ModBusWin64CreatorQtQuick::createApplication(int _argc, char** _argv)
{
	if (!m_ModBusApp)
	{
		m_ModBusApp = new ModBusWin64Application(_argc, _argv);
	}

	return m_ModBusApp;
}

void ModBusWin64CreatorQtQuick::destroyApplication()
{
	MOD_FREE_MEMORY(m_ModBusApp);
}

void ModBusWin64CreatorQtQuick::createScreen()
{
	if (!g_pScreen)
	{
		g_pScreen = new ModBusWin64Screen(SCREEN_SIZE(1080, 720));
	}
}

void ModBusWin64CreatorQtQuick::destroyScreen()
{
	if (g_pScreen)
	{
		MOD_FREE_MEMORY(g_pScreen)
	}
}

ModBusMethod* ModBusWin64CreatorQtQuick::createModBusMethod()
{
	return new ModBusMethod();
}

void ModBusWin64CreatorQtQuick::destroyModBusMethod(ModBusMethod* _method)
{
	if (_method)
	{
		MOD_FREE_MEMORY(_method);
	}
}

WidgetBase* ModBusWin64CreatorQtQuick::createComponent(const ecComponentType& _type, const std::string& _id, QWidget* _parent, WidgetBase* _ref)
{
	WidgetBase* component = nullptr;

	return component;
}

void ModBusWin64CreatorQtQuick::destroyComponent(WidgetBase* _component)
{
	MOD_FREE_MEMORY(_component);
}