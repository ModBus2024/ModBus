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

void ConnectData::setDeviceInfo(const ModBusDeviceInfo& info)
{
	m_deviceInfo = info;
}

ModBusConnectionInfo ConnectData::getConnectInfo()
{
	return m_connectionInfo;
}

void ConnectData::setConnectInfo(const ModBusConnectionInfo& info)
{
	m_connectionInfo = info;
}