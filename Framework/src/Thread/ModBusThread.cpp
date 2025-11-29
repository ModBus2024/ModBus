#include <Thread/ModBusThread.h>
#include <Monitor/ModBusTimerMonitor.h>
#include <Thread/ModBusThreadDefine.h>
#include <CoMod.h> // Include Utilities

ModBusThread::ModBusThread(const ecModBusThreadId& _threadId, QObject* _parent) :
	QThread(_parent),
	m_threadId(_threadId)
{
	/* Init Thread */
}

ModBusThread::~ModBusThread()
{
	// ModBusThread destroying: Calling Finalize
	this->onFinalize();
}

bool ModBusThread::registerObject(QObject* _obj)
{
	bool bRtn = true;
	if (!_obj)
	{
		MODBUSLOG_ERROR("Object is NULL!! Register to Thread %d Failed!!", static_cast<int32_t>(m_threadId));
		bRtn = false;
	}
	else
	{
		MODBUSLOG_DEBUG("Registering Object to This Thread (Id: %d)!", static_cast<int32_t>(m_threadId));
		/*
		 * Move this object's owner ship to this thread
		 * -> This Object will live in this Thread's event loop 
		*/
		_obj->moveToThread(this);

		/*
		 * Binding safe-clean mechanism of register object with finished signal
		 * -> This object will be safely clean when this Thread finished it life-cycle 
		 *
		 * still using the restricted bool trick here, in order to support
		 * code using copy-init (e.g. `bool ok = connect(...)`)
		 * typedef void *Connection::*RestrictedBool;
		 * operator RestrictedBool() const { return d_ptr && isConnected_helper() ? &Connection::d_ptr : nullptr; }
		*/
		bool bIsConnected = QObject::connect(this, &QThread::finished, _obj, &QObject::deleteLater);
		if (!bIsConnected)
		{
			// Connection failure warning
			MODBUSLOG_ERROR("ThreadId: %d -- Failed to binding safe-cleaning mechanism!", static_cast<int32_t>(m_threadId));
			bRtn = bIsConnected;
		}
	}
	return bRtn;
}

void ModBusThread::run()
{

	/* Collect current Thread POSIX Id */
	m_POSIXThreadId = getCurrentNativeThreadId();
	MODBUSLOG_INFO("Running ModBusThread (Id: %d) - POSIX Id: %u", static_cast<int32_t>(m_threadId), m_POSIXThreadId);
	if ((m_threadId <= ecModBusThreadId::CORE_ZONE_BEGIN) || (m_threadId >= ecModBusThreadId::CORE_ZONE_END))
	{
		// Handle internal timer (run mainLoop) if ModBusThread is not CORE THREAD
		MODBUSLOG_INFO("Thread is not CORE_THREAD! Creating Internal Timer...!");
		if (m_internalTimerId == DWORD_MAX)
		{
			// Generate new TimerId
			m_internalTimerId = CoMod::Algorithm::Timer::generateTemporaryTimerId();
			// Create internal ModBusTimer
			auto pCallBack = std::bind(&ModBusThread::mainLoop, this);
			// Create new ModbusTimer
			const bool bStatus = ModBusTimerMonitor::getInstance()->createTimer(m_internalTimerId, 0, MODBUS_THREAD_LOOP_DELAY, pCallBack, m_threadId);

			// Handle if create ModBusTimer failed
			if (!bStatus)
			{
				// Roll back TimerId into FIFO
				CoMod::Algorithm::Timer::enqueueTimerId(m_internalTimerId);
				// Throw execption
				throw("Failed to create internal ModBusTimer! Abort!");
			}

			// Start Internal Timer
			MODBUSLOG_INFO("ModBusThread (Id: %d) - Start Internal Timer Id: %d!", static_cast<int32_t>(m_threadId), m_internalTimerId);
			ModBusTimerMonitor::getInstance()->startTimer(m_internalTimerId);
		}
		else
		{
			// Re-Start Internal Timer if it already created
			MODBUSLOG_INFO("ModBusThread (Id: %d) - Internal Timer already created! Re-Start Internal Timer Id: %d!", static_cast<int32_t>(m_threadId), m_internalTimerId);
			ModBusTimerMonitor::getInstance()->restartTimer(m_internalTimerId, 0, MODBUS_MAIN_DELAYTIME);
		}
	}

	// Call Base method (Call exec)
	QThread::run();
}

void ModBusThread::mainLoop()
{
	// Collect all ModBusTask existed in Task Queue
	// Aquired assign task mutex to avoid race condition
	m_assignTaskLock.lock();
	while (!m_taskQueue.empty())
	{
		m_vRunningTask.emplace_back(m_taskQueue.front());
		m_taskQueue.pop();
	}
	// Release lock
	m_assignTaskLock.unlock();

	// Execute all Tasks
	for (auto pTask : m_vRunningTask)
	{
		if (pTask)
		{
			// Run task
			doTask(pTask);
		}
		else
		{
			MODBUSLOG_WARNING("Cannot run task! ModBusTask is NULL!!");
		}
	}

	// Clear RunningTask list
	m_vRunningTask.clear();
	std::vector<std::shared_ptr<ModBusTask>>().swap(m_vRunningTask);
}

void ModBusThread::doTask(const std::shared_ptr<ModBusTask>& _task, const bool& _bCheckExpired)
{
	/* vu.chu: This logic should have Internal Watchdog to track running task
	* If run time take longer than 30 seconds -> Need to raise warning
	* If run time take longer than 60 seconds:
	*  -> Raise critical issue to ModBusWatchdog (Will implement later)
	*/
	if (!_task)
	{
		// If _task instance is invalid -> Abort doTask
		MODBUSLOG_ERROR("ModBusTask is NULL! Abort doTask!");
		return;
	}

	if ((_bCheckExpired == false) || (_task->isExpired()))
	{
		// This Task is expired -> Run immediately
		// If Task is not expired, but _bCheckExpired flag is false -> Run immediatly
		_task->execute();
	}
	else
	{
		// Get time until deadline
		const uint32_t nDelayMs = static_cast<uint32_t>(_task->timeUntilDeadline());
		// Run singleShot after nDelayMs (Execute in this Thread). This time, no need to check expired of task
		ModBusTimerMonitor::getInstance()->singleShot(nDelayMs, std::bind(&ModBusThread::doTask, this, _task, false), m_threadId);
	}
}

ModBusThread* ModBusThread::currentThread()
{
	// Return current Thread instance.
	ModBusThread* pCurrentThread = dynamic_cast<ModBusThread*>(QThread::currentThread());
	if (!pCurrentThread) MODBUSLOG_WARNING("CurrentThread pointer is NULL! Failed to convert/get current Thread from QThread::currentThread");
	return pCurrentThread;
}

void ModBusThread::onFinalize()
{
	MODBUSLOG_INFO("Destroying ModBusThread Id: %d!", static_cast<int32_t>(m_threadId));
}

uint32_t ModBusThread::getCurrentNativeThreadId()
{
#if defined(Q_OS_WIN)
	return static_cast<std::uint32_t>(::GetCurrentThreadId());
#elif defined(Q_OS_LINUX) || defined(Q_OS_ANDROID)
#ifdef SYS_gettid
	return static_cast<std::uint32_t>(::syscall(SYS_gettid));
#else
	// glibc ≥ 2.30 has gettid() in unistd.h
	return static_cast<std::uint32_t>(::gettid());
#endif
#elif defined(Q_OS_MAC)
	std::uint32_t tid = 0;
	(void) ::pthread_threadid_np(nullptr, &tid);
	return tid;
#else
	// Portable fallback: stable numeric hash of std::thread::id
	auto sid = std::this_thread::get_id();
	return static_cast<std::uint32_t>(std::hash<std::thread::id>{}(sid));
#endif
}
