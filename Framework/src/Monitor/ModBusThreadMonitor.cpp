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
    MODBUSLOG_INFO("[Singleton] Created new ModBusThreadMonitor Instance!!");
}

ModBusThreadMonitor::~ModBusThreadMonitor()
{
	/* Do nothing at this moment... */
}

bool ModBusThreadMonitor::registerObject(QObject* _obj, const ecModBusThreadId& _threadId)
{
	bool bRtn = true;
	ModBusThread* pThread = nullptr;
	// Check if _threadId is valid
	if ((_threadId > ecModBusThreadId::NONE) && (_threadId < ecModBusThreadId::MAX))
	{
		bool bCreateThreadFlag = true;
		if (m_threads.find(_threadId) == m_threads.end())
		{
			// Request create a new ModBusThread and start in case Thread is not exist before
			MODBUSLOG_WARNING("ThreadId (%d) is not exist! Consider to create a new one...", static_cast<int32_t>(_threadId));
			bCreateThreadFlag = createThread(_threadId);
		}

		// Get specified ModBusThread instance
		if (bCreateThreadFlag)
		{
			pThread = m_threads[_threadId];
			if (pThread)
			{
				// If instance is exist (Not NULL) -> Perform register obj
				// No need to check NULL for _obj here because it will be checked in ModBusThread::registerObject
				bRtn = pThread->registerObject(_obj);
			}
			else
			{
				MODBUSLOG_ERROR("Thread with Id (%d) is NULL!", static_cast<int32_t>(_threadId));
				bRtn = false;
			}
		}
		else
		{
			MODBUSLOG_ERROR("Thread with Id (%d) is created FAILED!", static_cast<int32_t>(_threadId));
			bRtn = false;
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

eDestroyThreadError ModBusThreadMonitor::stopThread(ModBusThread* _pThread, const uint32_t& _waitMs, const bool& _bForce)
{
	eDestroyThreadError rtnCode = E_STOP_OK;

	if (_pThread)
	{
		if (ModBusThread::currentThread() == _pThread)
		{
			// Request stop Thread from Same Thread. May cause deadlock -> Abort
			MODBUSLOG_ERROR("Called Stop Thread from The same thread! Abort!!!");
			rtnCode = E_CALLED_FROM_SAME_THREAD;
		}
		else
		{
			// Trying to stop Thread Loop through QThread::quit()
			_pThread->quit();

			// Wait thread finished its own loop in _waitMs (Miliseconds)
			const bool bQuitFlag = _pThread->wait(_waitMs);

			if (!bQuitFlag)
			{
				/*
				* Safe Quit Loop failed.
				* Notice: This is critical condition. Stop Thread process should not reach here!!!
				* Notice: All return code in this condition must have specified policy action!!!
				*/
				MODBUSLOG_WARNING("Thread (Id: %d) failed while quit looper!", static_cast<int32_t>(_pThread->getThreadId()));
				rtnCode = E_WAIT_TIMED_OUT;
				if (_bForce)
				{
					// If force terminate flag was enabled
					MODBUSLOG_WARNING("Force Terminate Option enabled! Forcing to terminate Thread (Id: %d)...!", static_cast<int32_t>(_pThread->getThreadId()));

					// Force terminate ModBusThread. Timeout value is 200 Ms
					_pThread->terminate();
					const bool bTerminateFlag = _pThread->wait(FORCE_TERMINATE_TIME_OUT);
					if (bTerminateFlag)
					{
						MODBUSLOG_WARNING("Force Terminate Thread (Id: %d) Successfully!", static_cast<int32_t>(_pThread->getThreadId()));
						rtnCode = E_FORCE_TERMINATED_ISSUED;
					}
					else
					{
						// Terminated Timed out. Treat as Fatal.
						MODBUSLOG_FATAL("Force Terminate Thread (Id: %d) Timed Out!", static_cast<int32_t>(_pThread->getThreadId()));
						rtnCode = E_FORCE_JOIN_TIMED_OUT;
					}
				}
			}
		}
	}
	else
	{
		MODBUSLOG_ERROR("ModBusThread Pointer is NULL! Invalid Thread instance! Abort!");
		rtnCode = E_INTERNAL_ERROR;
	}

	return rtnCode;
}

bool ModBusThreadMonitor::destroyThread(const ecModBusThreadId& _threadId, const uint32_t& _waitMs, const bool& _bForce)
{
	bool bRtn = true;
	if ((_threadId <= ecModBusThreadId::NONE) || (_threadId >= ecModBusThreadId::MAX))
	{
		MODBUSLOG_ERROR("Invalid Thread Id (%d)! Abort!!", static_cast<int32_t>(_threadId));
		bRtn = false;
	}
	else
	{
		if (!isBoundaryThreadId(_threadId))
		{
			// If ThreadId is a legal Id (Not a boundary Thread Id)
			auto pIter = m_threads.find(_threadId);
			if (pIter != m_threads.end())
			{
				// If ModBusThread instance found in list -> Try to stop ModBusThread
				eDestroyThreadError stopErr = stopThread(pIter->second, _waitMs, _bForce);
				MODBUSLOG_DEBUG("Stop Thread (Id: %d) returned with Error Code: %u!", static_cast<int32_t>(_threadId), stopErr);

				if ((stopErr == E_STOP_OK) || (stopErr == E_FORCE_TERMINATED_ISSUED))
				{
					// Detroy ModBusThread itself
					if (ModBusThread::currentThread() == dynamic_cast<ModBusThread*>(pIter->second))
					{
						MODBUSLOG_DEBUG("Called delete Thread (Id: %d) in the owner Thread! Directly Deallocated ModBusThread Instance!", static_cast<int32_t>(_threadId));
						MOD_FREE_MEMORY(pIter->second);
					}
					else
					{
						MODBUSLOG_DEBUG("Called delete Thread (Id: %d) in another Thread! Called deleteLater on ModBusThread Instance!", static_cast<int32_t>(_threadId));
						// Called delete Later
						pIter->second->deleteLater();
					}

					// Remove Thread pointer out of ModBusThread List
					m_threads.erase(pIter);

					if (stopErr == E_FORCE_TERMINATED_ISSUED)
					{
						MODBUSLOG_WARNING("Thread (Id: %d) was be force terminated (Still Successfully)! Need raise DTC to DiagMgr!!");
						// Set DTC to Diag/ThreadPolicy to handle warning (Implement later) ...
					}
				}
				else
				{
					// Handle policy...
					// Will be implement later
					MODBUSLOG_FATAL("There is an exception was occured during Stop Thread (Id: %d)!! But action for these Policies is not implemented yet!!", static_cast<int32_t>(_threadId));
					bRtn = false;
				}
			}
			else
			{
				MODBUSLOG_ERROR("ModBusThread (Id: %d) not found in list! Abort!!", static_cast<int32_t>(_threadId));
				bRtn = false;
			}
		}
		else
		{
			MODBUSLOG_ERROR("ThreadId (%d) is a boundary Id and not usable as a concrete threadId!", static_cast<int32_t>(_threadId));
			bRtn = false;
		}
	}


	return bRtn;
}