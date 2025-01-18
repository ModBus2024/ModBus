#include<Common/SharedData.h>

ModBusSharedData* ModBusSharedData::m_pInstance = nullptr;

ModBusSharedData* ModBusSharedData::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new ModBusSharedData();
	}

	return m_pInstance;
}

bool ModBusSharedData::initialize()
{
	m_bQuitProgram = false;
	return true;
}

void ModBusSharedData::setTerminateProgramStatus(bool _status)
{
	m_bQuitProgram = _status;
}

bool ModBusSharedData::getTerminateProgramStatus()
{
	return m_bQuitProgram;
}

COMOD_ALGORITHM_COMMON_SPLITSTRING ModBusSharedData::getSplitStringPtr()
{
	return std::bind(&CoMod::Algorithm::Common::spitString, std::placeholders::_1, std::placeholders::_2);
}

COMOD_ALGORITHM_COMMON_REPLACESUBSTRING ModBusSharedData::getReplaceSubString()
{
	return std::bind(&CoMod::Algorithm::Common::replaceSubString, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
}

COMOD_ALGORITHM_COMMON_ANGLETOCOORDINATE ModBusSharedData::getAngleToCoordinate()
{
	return std::bind(&CoMod::Algorithm::Common::angleToCoordinate, std::placeholders::_1);
}

COMOD_ALGORITHM_COMMON_STRINGTONUMBER ModBusSharedData::getStringtoNumber()
{
	return std::bind(&CoMod::Algorithm::Common::stringToNumber, std::placeholders::_1);
}