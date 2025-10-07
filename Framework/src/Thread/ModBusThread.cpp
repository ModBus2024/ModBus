#include <Thread/ModBusThread.h>
#include <Common/ModBusLoggerDef.h>
#include <Thread/ModBusTask.h>

ModBusThread::ModBusThread(const ecModBusThreadId& _threadId, QObject* _parent) :
	QThread(_parent),
	m_threadId(_threadId)
{
	// Init Thread
}

ModBusThread::~ModBusThread()
{
	// Implement safety mechanism to cleanning Thread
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

}

void ModBusThread::doTask(const std::shared_ptr<ModBusTask>& _task)
{
	/* Code here... */
}
