#include <Monitor/ModBusThreadMonitor.h>
#include <Common/ModBusDef.h>
#include <Common/ModBusLoggerDef.h>

ModBusThreadMonitor* ModBusThreadMonitor::m_pInstance = nullptr;

ModBusThreadMonitor* ModBusThreadMonitor::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new(std::nothrow) ModBusThreadMonitor();
	}

	return m_pInstance;
}

ModBusThreadMonitor::ModBusThreadMonitor()
{
	/* Do nothing at this moment... */
}

ModBusThreadMonitor::~ModBusThreadMonitor()
{
	/* Do nothing at this moment... */
}

bool ModBusThreadMonitor::registerObject(QObject* _obj, const ecModBusThreadId& _threadId)
{
	bool bRtn = true;
	/* Do nothing at this moment... */
	return bRtn;
}

ModBusThread* ModBusThreadMonitor::createThread(const ecModBusThreadId& _threadId)
{
	ModBusThread* pThread = nullptr;
	/* Do nothing at this moment... */
	return pThread;
}