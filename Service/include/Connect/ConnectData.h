#pragma once
#include<Core/pch.h>
#include<ModBusConnectType.h>
#include<Connect/ConnectData.h>

class ConnectData
{
public:
	ConnectData() = default;
	virtual ~ConnectData() = default;

	virtual bool onInitialize();
	virtual void onFinalize();
	virtual void onUpdate();

	ModBusDeviceInfo getDeviceInfo();
	void setDeviceInfo(const ModBusDeviceInfo&);

	ModBusConnectionInfo getConnectInfo();
	void setConnectInfo(const ModBusConnectionInfo&);

private:
	ModBusDeviceInfo m_deviceInfo;
	ModBusConnectionInfo m_connectionInfo;
	std::mutex m_lock;
};