#include <Thread/ModBusTask.h>
#include <Common/ModBusLoggerDef.h>

ModBusTask::ModBusTask(const WORK_FUNC& _job, const MOD_CHRONO_TIME_POINT& _deadline) :
	m_job(_job),
	m_deadline(_deadline)
{
	if (!_job || (_deadline == MOD_CHRONO_TIME_POINT()))
	{
		// Dump warning in case default value was passed when allocating ModBusTask
		MODBUSLOG_WARNING("Default WORK_FUNC or Deadline was passed in to ModBusTask!");
	}
}

MOD_CHRONO_TIME_POINT ModBusTask::deadline() const
{
	return m_deadline;
}

void ModBusTask::setDeadline(const MOD_CHRONO_TIME_POINT& _newDeadline)
{
	// Set new deadline
	m_deadline = _newDeadline;
}

uint64_t ModBusTask::timeUntilDeadline() const
{
	MOD_CHRONO_TIME_DURATION duration = m_deadline - std::chrono::steady_clock::now();
	std::chrono::milliseconds duration_Ms = std::chrono::duration_cast<std::chrono::milliseconds>(duration);
	
	// If duration is negative (Task is expired) -> Return 0
	return std::max(static_cast<uint64_t>(0), static_cast<uint64_t>(duration_Ms.count()));
}

bool ModBusTask::isExpired() const
{
	return (m_deadline <= std::chrono::steady_clock::now());
}

void ModBusTask::setWork(const WORK_FUNC& _newJob)
{
	if (!_newJob)
	{
		// Abort if new WORK_FUNC is NULL
		MODBUSLOG_WARNING("New WORK FUNC is NULL! Please check!");
		return;
	}

	// Set new job if valid
	m_job = _newJob;
}

void ModBusTask::execute()
{
	// Make crask if callable work pointer is NULL
	MOD_ASSERT(m_job && "WORK_FUNC callable is NULL! Abort!!");

	// Execute Job
	m_job();
}