#include<ModBus.h>

std::unordered_map<ecServiceType, ModBusService*> g_servicePtrList;

ModBusService* getServicePtr(const ecServiceType& _serviceType)
{
	auto iter = g_servicePtrList.find(_serviceType);
	if (g_servicePtrList.end() != iter)
	{
		return (*iter).second;
	}

	qDebug() << "Cannot find service in serviceList";
	return nullptr;
}

bool addServicePtr(ModBusService* _service)
{
	for (auto servicePtr : g_servicePtrList)
	{
		if (_service == servicePtr.second)
		{
			qDebug() << "Service is allready registered";
			return false;
		}
	}
	g_servicePtrList.emplace(_service->getServiceId(), _service);
	return true;
}

bool createService()
{
	bool bRtn = true;
	for (int i = (int)ecServiceType::None; i < (int)ecServiceType::MAX; i++)
	{
		ecServiceType servicePtr = static_cast<ecServiceType>(i);
		switch (servicePtr)
		{
		case ecServiceType::System:
			if (!addServicePtr(new SystemService()))
			{
				qDebug() << "Failed to add SystemService";
				bRtn = false;
			}
			break;
		default:
			break;
		}
	}
	return bRtn;
}

bool initService()
{
	for (auto servicePtr : g_servicePtrList)
	{
		if (servicePtr.second)
		{
			if (!servicePtr.second->onInitialize())
			{
				return false;
			}
		}
		else
		{
			qDebug() << "There are one or some Services is NULL!";
			return false;
		}
	}
	return true;
}

void destroyService()
{
	for (auto servicePtr : g_servicePtrList)
	{
		if (servicePtr.second)
		{
			servicePtr.second->onFinalize();
			MOD_FREE_MEMORY(servicePtr.second);
		}
	}

	// Clear service map
	g_servicePtrList.clear();
	std::unordered_map<ecServiceType, ModBusService*>().swap(g_servicePtrList);
}

namespace ModBus
{
	namespace System
	{
		bool action(const int& _actionID, const int& _arg)
		{
			bool bRtn = false;
			ModBusService* servicePtr = getServicePtr(ecServiceType::System);
			if (servicePtr)
			{
				bRtn = servicePtr->action(_actionID, _arg);
			}
			else
			{
				qDebug() << "Failed to get Service pointer!";
				return bRtn;
			}
			return bRtn;
		}
	}
}