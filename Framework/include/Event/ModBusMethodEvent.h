#pragma once
#include<Event/ModBusEventBase.h>
#include<Common/ModBusDef.h>

class MOD_API ModBusMethodEvent : public ModBusEventBase
{
public:
	ModBusMethodEvent(const ecMethodId& _methodId, std::string _objectName="", std::string _keyword="", const int& _arg1=(int)DWORD_MAX, const int& _arg2=(int)DWORD_MAX);
	virtual ~ModBusMethodEvent() = default;

public:
	ecMethodId m_methodId;
	std::string m_objectName;
	std::string m_keyword;
	int m_arg1;
	int m_arg2;
};