#include <Monitor/ModBusThreadMonitor.h>
#include <Common/ModBusDef.h>
#include <Common/ModBusLoggerDef.h>

/// @brief Returns true if @_threadId is one of the *zone boundary* sentinels
///        (i.e., not usable as a concrete thread id).
///
/// @param[in] _threadId  Logical thread id to test.
/// @return true  if @_threadId is exactly CORE_ZONE_BEGIN/CORE_ZONE_END or
///               SERVICE_ZONE_BEGIN/SERVICE_ZONE_END (a boundary/sentinel).
/// @return false otherwise.
///
bool isBoundaryThreadId(const ecModBusThreadId& _threadId)
{
	return	(_threadId == ecModBusThreadId::CORE_ZONE_BEGIN) ||
			(_threadId == ecModBusThreadId::CORE_ZONE_END) ||
			(_threadId == ecModBusThreadId::SERVICE_ZONE_BEGIN) ||
			(_threadId == ecModBusThreadId::SERVICE_ZONE_END);
}

ModBusThreadMonitor* ModBusThreadMonitor::m_pInstance = nullptr;

ModBusThreadMonitor* ModBusThreadMonitor::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new ModBusThreadMonitor();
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
	// Check if _threadId is valid
	if ((_threadId > ecModBusThreadId::NONE) && (_threadId < ecModBusThreadId::MAX))
	{
		if (m_threads.find(_threadId) != m_threads.end())
		{
			// Get specified ModBusThread instance
			ModBusThread* pThread = m_threads[_threadId];
			if (pThread)
			{
				// If instance is exist (Not NULL) -> Perform register obj
				// No need to check NULL for _obj here because it will be checked in ModBusThread::registerObject
				bRtn = pThread->registerObject(_obj);
			}
			else
			{
				MODBUSLOG_ERROR("Thread with Id (%d) is NULL!", static_cast<int32_t>(_threadId));
			}
		}
		else
		{
			MODBUSLOG_WARNING("ThreadId (%d) is not exist! Consider to create a new one...", static_cast<int32_t>(_threadId));
			// Request create a new ModBusThread and start
			bRtn = createThread(_threadId);
		}
	}
	else
	{
		MODBUSLOG_ERROR("ThreadId (%d) is INVALID!", static_cast<int32_t>(_threadId));
		bRtn = false;
	}

	return bRtn;
}

bool ModBusThreadMonitor::createThread(const ecModBusThreadId& _threadId)
{
	ModBusThread* pThread = nullptr;
	bool bRtn = true;
	// Check if ThreadId is usable as a concrete thread or not
	if (!isBoundaryThreadId(_threadId))
	{
		// Allocate new memory for ModBusThread instance
		pThread = new(std::nothrow) ModBusThread(_threadId);
		// Checked if ModBusThread instance was be allocate successfully
		if (pThread)
		{
			MODBUSLOG_INFO("ThreadId (%d) has been created! Starting Thread...", static_cast<int32_t>(_threadId));
			// Start Thread
			pThread->start();
			// Store owned pointer to m_threads map
			m_threads[_threadId] = pThread;
		}
		else
		{
			MODBUSLOG_ERROR("Failed to create ModBusThread (Id: %d)!", static_cast<int32_t>(_threadId));
			bRtn = false;
		}
	}
	else
	{
		MODBUSLOG_ERROR("ThreadId (%d) is a boundary Id and not usable as a concrete threadId!", static_cast<int32_t>(_threadId));
		bRtn = false;
	}

	return bRtn;
}