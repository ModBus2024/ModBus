#include<Core/ModBusMethod.h>

bool ModBusMethod::system_method(const ecMethodId& _methodId, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2) 
{
	switch (_methodId)
	{
	case ecMethodId::System_Quit:
		break;
	default:
		break;
	}

	return true;
}
