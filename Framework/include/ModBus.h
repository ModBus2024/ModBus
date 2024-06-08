#pragma once
#include<Core/pch.h>
#include<System/SystemService.h>
#include<ModBusSystemType.h>
#include<Common/ModBusDef.h>

class ModBusService;
namespace ModBus
{
	namespace System
	{
		bool action(const int& _actionID, const int& _arg = -1);
	}
}

extern ModBusService* getServicePtr(const ecServiceType& _serviceType);
extern bool addServicePtr(ModBusService* _service);
extern bool createService();
extern bool initService();
extern void destroyService();
extern std::unordered_map<ecServiceType, ModBusService*> g_servicePtrList;
