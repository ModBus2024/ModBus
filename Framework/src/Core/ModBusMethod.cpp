#include<Core/ModBusMethod.h>
#include <Common/ModBusLoggerDef.h>

bool ModBusMethod::onInitialize()
{
	m_bSceneChanged = false;
	return true;
}

void ModBusMethod::onFinalize()
{
	// Do nothing at this time
}

void ModBusMethod::onUpdate()
{
	if (m_bSceneChanged)
	{
		m_bSceneChanged = false;
	}
}

void ModBusMethod::onSceneChanged()
{
	m_bSceneChanged = true;
}

bool ModBusMethod::runMethod(const ecMethodId& _methodId, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2)
{
	// Get current method's information
	MethodInfo currentMethodInfo;
	currentMethodInfo.set(_methodId, _objectName, _keyword, _arg1, _arg2);

	if (m_prevMethodInfo != currentMethodInfo)
	{
		m_prevMethodInfo = currentMethodInfo;
		return runInternalMethod(_methodId, _objectName, _keyword, _arg1, _arg2);
	}
	else
	{
		MODBUSLOG_WARNING ("MethodId is requested again with too short interval!");
		return false;
	}
}

bool ModBusMethod::runInternalMethod(const ecMethodId& _methodId, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2)
{
	return system_method(_methodId, _objectName, _keyword, _arg1, _arg2);
}
