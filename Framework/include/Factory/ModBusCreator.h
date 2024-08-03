#pragma once
#include <Core/pch.h>

// Prototies
class ModBusApplication;
class ModBusDevice;
class ModBusMethod;
class ModBusWindow;
class ModBusScreen;
<<<<<<< HEAD
== == == =
			 class IModBusExternalLogger;
class IWidgetBase;
>>>>>>> bd07051 ([UI/API] Updated code for create + init child component in window)
enum class ecComponentType;

class MOD_API IModBusCreator
{
public:
	IModBusCreator() = default;
	virtual ~IModBusCreator() = default;

	virtual ModBusApplication *createApplication(int _argc, char **_argv) = 0;
	virtual void destroyApplication() = 0;

	virtual void createScreen() = 0;
	virtual void destroyScreen() = 0;

	virtual ModBusMethod *createModBusMethod() = 0;
	virtual void destroyModBusMethod(ModBusMethod *) = 0;

	// virtual ModBusWindow* createModBusWindow() = 0;
	// virtual void destroyModBusWindow() = 0;

	// virtual ModBusDevice* createModBusDevice() = 0;
	// virtual void destroyModBusDevice() = 0;

	virtual IWidgetBase *createComponent(const ecComponentType &, const std::string &, QWidget *) = 0;
	virtual void destroyComponent(IWidgetBase *) = 0;

protected:
	ModBusApplication *m_ModBusApp;
};

extern IModBusCreator *g_ModBusCreator;
extern IModBusCreator *createModBusCreator();
extern void destroyModBusCreator();
