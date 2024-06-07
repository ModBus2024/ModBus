#include<Core/pch.h>
#include<ModBus.h>
#include<Factory/ModBusCreator.h>

class MOD_API ModBusSharedData
{
public:
	virtual ~ModBusSharedData() = default;
	static ModBusSharedData* getInstance();
	bool initialize();
	void setTerminateProgramStatus(bool _status);
	bool getTerminateProgramStatus();
	
private:
	ModBusSharedData() = default;
	static ModBusSharedData* m_pInstance;
	
private:
	bool m_bQuitProgram;
};