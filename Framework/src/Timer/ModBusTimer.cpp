#include<Timer/ModBusTimer.h>

ModBusTimer* ModBusTimer::m_instance = nullptr;

ModBusTimer* ModBusTimer::getInstance()
{
	if (!m_instance)
	{
		m_instance = new ModBusTimer();
	}

	return m_instance;
}
