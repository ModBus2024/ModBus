#pragma once
#include<Interface/ModBusService.h>
#include<ModBusSystemType.h>

class ConnectControl;
class ConnectService : public ModBusService
{
public:
	ConnectService();
	virtual ~ConnectService();

	virtual bool onInitialize() override;
	virtual void onFinalize() override;
	virtual void update() override;
	virtual void dispatchEvent(ModBusEventBase*) override;

public:
	bool action(const int& _actionID, const int& _arg1 = -1) override;

private:
	ConnectControl* m_pControl = nullptr;
};
