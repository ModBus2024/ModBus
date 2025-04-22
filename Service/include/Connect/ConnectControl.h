#pragma once
#include<Core/pch.h>
#include<ModBusConnectType.h>
#include<Interface/ConnectEngineListener.h>

class ConnectEngine;
class ConnectData;
class ConnectControl : public IConnectEngineListener
{
public:
	ConnectControl() = default;
	virtual ~ConnectControl() = default;

	virtual bool onInitialize();
	virtual void onFinalize();
	virtual void onUpdate();

	void onConnectStatusChanged(const ModBusDeviceInfo&, const bool&) override;
	void onCreateConnectionResponse(const ModBusConnectionInfo&) override;

private:
	ConnectEngine* m_pEngine;
	ConnectData* m_pData;
};