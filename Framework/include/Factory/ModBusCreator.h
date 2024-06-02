#pragma once
#include<Core/pch.h>

// Prototies
class ModBusApplication;
class ModBusDevice;
class ModBusMethod;
class ModBusWindow;
class Screen;

class IModBusCreator
{
public:
	IModBusCreator() = default;
	virtual ~IModBusCreator() = default;
	
	virtual	ModBusApplication* createApplication() = 0;
	virtual void destroyApplication() = 0;

	//virtual Screen* createScreen() = 0;
	//virtual void destroyScreen() = 0;

	//virtual ModBusMethod* createModBusMethod() = 0;
	//virtual void destroyModBusMethod() = 0;

	//virtual ModBusWindow* createModBusWindow() = 0;
	//virtual void destroyModBusWindow() = 0;

	//virtual ModBusDevice* createModBusDevice() = 0;
	//virtual void destroyModBusDevice() = 0;
};

extern ModBusApplication* g_ModBusApp;
