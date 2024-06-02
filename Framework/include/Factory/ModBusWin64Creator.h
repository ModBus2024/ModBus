#pragma once
#include<Factory/ModBusCreator.h>

class ModBusWin64Creator : public IModBusCreator
{
	ModBusWin64Creator() = default;
	virtual ~ModBusWin64Creator() = default;
	
	virtual	ModBusApplication* createApplication() override;
	virtual void destroyApplication() override;

	//virtual Screen* createScreen() override;
	//virtual void destroyScreen() override;

	//virtual ModBusMethod* createModBusMethod() override;
	//virtual void destroyModBusMethod() override;

	//virtual ModBusWindow* createModBusWindow() override;
	//virtual void destroyModBusWindow() override;

	//virtual ModBusDevice* createModBusDevice() override;
	//virtual void destroyModBusDevice() override;
};