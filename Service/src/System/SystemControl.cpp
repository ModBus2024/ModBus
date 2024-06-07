#include<System/SystemControl.h>
#include<Event/ModBusEventHandler.h>
#include<Common/SharedData.h>

bool SystemControl::onInitialize()
{
	return true;
}

void SystemControl::onFinalize()
{

}

void SystemControl::shutDown()
{
	ModBusSharedData::getInstance()->setTerminateProgramStatus(true);
}