#include<Core/pch.h>
#include<ModBus.h>
#include<CoMod.h>
#include<Factory/ModBusCreator.h>
#include<Common/ModBusDef.h>

class MOD_API ModBusSharedData
{
public:
	virtual ~ModBusSharedData() = default;
	static ModBusSharedData* getInstance();
	bool initialize();

	void setTerminateProgramStatus(bool _status);
	bool getTerminateProgramStatus();

	// Get function pointer of splitstring algorihm from CoMod
	COMOD_ALGORITHM_COMMON_SPLITSTRING getSplitStringPtr();
	COMOD_ALGORITHM_COMMON_REPLACESUBSTRING getReplaceSubString();
	COMOD_ALGORITHM_COMMON_ANGLETOCOORDINATE getAngleToCoordinate();
	COMOD_ALGORITHM_COMMON_STRINGTONUMBER getStringtoNumber();
	
private:
	ModBusSharedData() = default;
	static ModBusSharedData* m_pInstance;
	
private:
	bool m_bQuitProgram;
};