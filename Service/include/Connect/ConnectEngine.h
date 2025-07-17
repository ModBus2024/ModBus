#pragma once
#include<Core/pch.h>
#include<Interface/ModBusDeviceListener.h>
#include<Interface/ConnectEngineListener.h>

class ConnectEngine : public IModBusDeviceListener
{
public:
	ConnectEngine() = default;
	virtual ~ConnectEngine() = default;

	virtual bool onInitialize();
	virtual void onFinalize();
	virtual void onUpdate();
	bool registerListener(IConnectEngineListener*);

	void onConnectStatusChanged(const EDeviceInfo&, const bool&) override;
	void onCreateConnectionResponse(const EConnectionInfo&) override;

private:
	std::mutex m_eventLock;
	std::vector<IConnectEngineListener*> m_listeners;
};