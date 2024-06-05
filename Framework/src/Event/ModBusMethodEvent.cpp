#include<Event/ModBusMethodEvent.h>

ModBusMethodEvent::ModBusMethodEvent(const ecMethodId& _methodId, std::string _objectName/*=""*/, std::string _keyword/*=""*/, const int& _arg1/*=(int)DWORD_MAX*/, const int& _arg2/*=(int)DWORD_MAX*/) :
	ModBusEventBase("Method", ecEventType::Method)
{
	m_methodId = _methodId;
	m_objectName = _objectName;
	m_keyword = _keyword;
	m_arg1 = _arg1;
	m_arg2 = _arg2;
}