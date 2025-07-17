#include<Connect/ConnectData.h>
#include<Event/ModBusEventHandler.h>
#include<Common/SharedData.h>

bool ConnectData::onInitialize()
{
	return true;
}

void ConnectData::onFinalize()
{

}

void ConnectData::onUpdate()
{
	// Nothing to do at this momment
}

ModBusDeviceInfo ConnectData::getDeviceInfo()
{
	return m_deviceInfo;
}

void ConnectData::setDeviceInfo(const ModBusDeviceInfo& _info)
{
	m_deviceInfo = _info;
}

ModBusConnectionInfo ConnectData::getConnectInfo()
{
	return m_connectionInfo;
}

void ConnectData::setConnectInfo(const ModBusConnectionInfo& _info)
{
	m_connectionInfo = _info;
}