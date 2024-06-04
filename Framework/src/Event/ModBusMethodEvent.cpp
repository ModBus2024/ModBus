#include<Event/ModBusMethodEvent.h>

ModBusMethodEvent::ModBusMethodEvent(const ecMethodId& _methodId) :
	ModBusEventBase("Method", ecEventType::Method)
{

}