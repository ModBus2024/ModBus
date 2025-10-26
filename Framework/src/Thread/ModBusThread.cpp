#include <Thread/ModBusThread.h>
#include <Common/ModBusLoggerDef.h>
#include <Thread/ModBusTask.h>
#include <Monitor/ModBusTimerMonitor.h>
#include <CoMod.h> // Include Utilities

ModBusThread::ModBusThread(const ecModBusThreadId& _threadId, QObject* _parent) :
	QThread(_parent),
	m_threadId(_threadId)
{
	/* Init Thread */
	if ((_threadId < ecModBusThreadId::CORE_ZONE_BEGIN) || (_threadId > ecModBusThreadId::CORE_ZONE_END))
	{
		MODBUSLOG_INFO("Thread is not CORE_THREAD! Creating Internal Timer...!");
		// Generate new TimerId
		m_internalTimerId = CoMod::Algorithm::Timer::generateTemporaryTimerId(static_cast<int32_t>(ecModBusTimerId::MAX));
		// Create internal ModBusTimer
		auto pCallBack = std::bind(&ModBusThread::mainLoop, this);
		// Create new ModbusTimer
		const bool bStatus = ModBusTimerMonitor::getInstance()->createTimer(m_internalTimerId, 0, MODBUS_MAIN_DELAYTIME, pCallBack, ecModBusThreadId::MAX);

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
}

ModBusThread::~ModBusThread()
{
	// Implement safety mechanism to cleanning Thread
	ModBusTimerMonitor::getInstance()->destroyTimer(m_internalTimerId);
}

ecModBusThreadId ModBusThread::getThreadId() const
{
	return m_threadId;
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

void ModBusThread::mainLoop()
{
	MODBUSLOG_DEBUG("Run mainLoop in ModBusThread (Id: %d)!", static_cast<int32_t>(m_threadId));
}

void ModBusThread::doTask(const std::shared_ptr<ModBusTask>& _task)
{
	/* Code here... */
}
