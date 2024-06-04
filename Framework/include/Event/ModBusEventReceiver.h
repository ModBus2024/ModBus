#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<Event/ModBusEventBase.h>

class MOD_API IModBusEventReceiver
{
public:
	IModBusEventReceiver(const ecReceiverId& _receiverId) : m_receiverId{_receiverId} {}
	virtual ~IModBusEventReceiver() = default;
	virtual void dispatchEvent(ModBusEventBase*) = 0;
	MOD_FORCE_INLINE ecReceiverId getRecevierId() { return m_receiverId; }

protected:
	ecReceiverId m_receiverId;
};