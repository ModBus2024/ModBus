#pragma once
#include<Core/pch.h>

enum class ecEventType
{
	None = -1,
	Method,
	Popup,
	Notify,
	Transition
};

class IEventDispatcher;
class IModBusEventReceiver;
class MOD_API ModBusEventBase
{
public:
	friend class IEventDispatcher;
	friend class IModBusEventReceiver;
	virtual ~ModBusEventBase() = default;
	MOD_FORCE_INLINE virtual std::string getName() { return m_name; }
	MOD_FORCE_INLINE virtual ecEventType getType() { return m_type; }
	
protected:
	ModBusEventBase(const std::string& _name, const ecEventType& _type, bool _handled=false) :
		m_name {_name}, m_type{_type}, m_bHandled{_handled} {}

	std::string m_name;
	ecEventType m_type;
	bool m_bHandled;
};
