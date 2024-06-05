#include<System/SystemService.h>

SystemService::SystemService() :
	ModBusService()
{
	m_pSystemControl = nullptr;
}

SystemService::~SystemService()
{
	if (m_pSystemControl)
	{
		delete m_pSystemControl;
		m_pSystemControl = nullptr;
	}
}