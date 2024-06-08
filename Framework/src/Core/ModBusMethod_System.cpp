#include<Core/ModBusMethod.h>
#include<ModBus.h>

bool ModBusMethod::system_method(const ecMethodId& _methodId, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2) 
{
	bool bRtn = false;
	switch (_methodId)
	{
	case ecMethodId::System_Quit:
		bRtn = ModBus::System::action((int)ecSystemActionID::Quit);
		break;
	default:
		break;
	}

	return bRtn;
}
