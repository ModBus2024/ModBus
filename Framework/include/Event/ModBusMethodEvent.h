#pragma once
#include<Event/ModBusEventBase.h>
#include<Common/ModBusDef.h>

class MOD_API ModBusMethodEvent : public ModBusEventBase
{
public:
	ModBusMethodEvent(const ecMethodId& _methodId);
	virtual ~ModBusMethodEvent() = default;

protected:
	ecMethodId _methodId;
};