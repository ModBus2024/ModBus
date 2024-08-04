#pragma once
#include <Factory/ModBusWin64Creator.h>

// Core include
#include <Core/ModBusWin64Application.h>
#include <Core/ModBusWin64Screen.h>
#include <Core/ModBusMethod.h>

// Common include
#include <Common/ModBusDef.h>
#include <Common/ModBusLoggerDef.h>

// Component include
#include <Component/ModBusButton_Style.h>
#include <Component/ModBusCard_TCP.h>
#include <Component/ModBusIcon.h>
#include <Component/ModBusTextImage.h>

IModBusCreator *g_ModBusCreator = nullptr;
ModBusScreen *g_pScreen = nullptr;

IModBusCreator *createModBusCreator()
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

ModBusApplication *ModBusWin64Creator::createApplication(int _argc, char **_argv)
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

ModBusMethod *ModBusWin64Creator::createModBusMethod()
{
	return new ModBusMethod();
}

void ModBusWin64Creator::destroyModBusMethod(ModBusMethod *_method)
{
	if (_method)
	{
		MOD_FREE_MEMORY(_method);
	}
}

IWidgetBase *ModBusWin64Creator::createComponent(const ecComponentType &_type, const std::string &_id, QWidget *_parent)
{
	IWidgetBase *component = nullptr;
	if (!_parent || ecComponentType::None == _type)
	{
		MODBUSLOG_ERROR("Parent widget is null or Component type is None!");
		return component;
	}

	switch (_type)
	{
	case ecComponentType::Style_Button:
		component = new ModBusButton_Style(_parent, _id);
		break;
	case ecComponentType::Normal_Button:
		MODBUSLOG_INFO("Normal button component type is not supported yet!");
		break;
	case ecComponentType::Label:
		MODBUSLOG_INFO("Label component type is not supported yet!");
		break;
	case ecComponentType::TextField:
		MODBUSLOG_INFO("Normal button component type is not supported yet!");
		break;
	case ecComponentType::Card:
		component = new ModBusCard_TCP(_parent);
		break;
	case ecComponentType::Window:
		MODBUSLOG_INFO("Window component type is not supported yet!");
		break;
	case ecComponentType::TextImage:
		component = new ModBusTextImage(_parent, _id);
		break;
	case ecComponentType::Icon:
		component = new ModBusIcon(_parent, _id);
		break;
	default:
		MODBUSLOG_ERROR("Invalid component type!");
		break;
	}

	return component;
}

void ModBusWin64Creator::destroyComponent(IWidgetBase *_component)
{
	MOD_FREE_MEMORY(_component);
}