#pragma once
#include<Interface/ModBusService.h>
#include<ModBusSystemType.h>

class SystemControl;
class SystemService : public ModBusService
{
public:
	SystemService();
	virtual ~SystemService();

	virtual bool onInitialize() override;
	virtual void onFinalize() override;
	virtual void update() override;
	virtual void dispatchEvent(ModBusEventBase*) override;

public:
	SystemControl* registerID();
	bool action(const ModBus::ecSystemActionID& _actionID, const int& _arg1 = -1);

	// Service APIs
	void shutDown();

private:
	SystemControl* m_pSystemControl;
};