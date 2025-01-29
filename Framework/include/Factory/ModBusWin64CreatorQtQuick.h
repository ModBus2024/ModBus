#pragma once
#include <Factory/ModBusCreator.h>

class MOD_API ModBusWin64CreatorQtQuick : public IModBusCreator
{
public:
	ModBusWin64CreatorQtQuick() = default;
	virtual ~ModBusWin64CreatorQtQuick() = default;

	virtual ModBusApplication* createApplication(int _argc, char** _argv) override;
	virtual void destroyApplication() override;

	virtual void createScreen() override;
	virtual void destroyScreen() override;

	virtual ModBusMethod* createModBusMethod() override;
	virtual void destroyModBusMethod(ModBusMethod* _method) override;

	// virtual ModBusWindow* createModBusWindow() override;
	// virtual void destroyModBusWindow() override;

	// virtual ModBusDevice* createModBusDevice() override;
	// virtual void destroyModBusDevice() override;

	virtual WidgetBase* createComponent(const ecComponentType&, const std::string&, QWidget*, WidgetBase*) override;
	virtual void destroyComponent(WidgetBase*) override;
};