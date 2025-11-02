#pragma once
#include <Core/pch.h>

/*
 * ModBusTask
 * -----------
 * Represents a single Modbus job unit containing an executable function and its
 * associated deadline or timeout constraint.
 *
 * Responsibilities:
 *  - Encapsulates a callable Modbus job (WORK_FUNC) and its timing metadata.
 *  - Provides methods to execute, check expiration, or measure remaining time.
 *  - Serves as the basic scheduling element for ModBusThread and ModBusWorker.
 *  - Ensures each Modbus operation is executed in a controlled, time-aware manner.
 *
 * Design notes:
 *  - Designed for lightweight task scheduling and timeout tracking using
 *    std::chrono::steady_clock for precise timing.
 *  - Used internally by ModBusThread to manage pending or delayed tasks.
 *  - Also utilized by ModBusWorker to execute individual jobs within a thread pool.
 *  - Can be extended to include priority levels, retry counters, or diagnostic info.
 */

using WORK_FUNC = std::function<void()>;
using MOD_CHRONO_TIME_POINT = std::chrono::steady_clock::time_point;
using MOD_CHRONO_TIME_DURATION = std::chrono::steady_clock::duration;

class MOD_API ModBusTask
{
public:
	ModBusTask(const WORK_FUNC& _job=nullptr, const MOD_CHRONO_TIME_POINT& _deadline=MOD_CHRONO_TIME_POINT());
	virtual ~ModBusTask() = default;

	/*
	 * Returns the absolute deadline of this task.
	 *
	 * @param[in] N/A
	 * @param[out] <std::chrono::steady_clock::time_point> Deadline timestamp for this task.
	 */
	MOD_FORCE_INLINE MOD_CHRONO_TIME_POINT deadline() const
	{
		return m_deadline;
	}

	/*
     * Sets the execution deadline for this ModBusTask.
     *
     * @param[in] deadline  The absolute time point (std::chrono::steady_clock::time_point)
     *                      representing when the task should be executed or considered expired.
     * @param[out] N/A
     *
     * @details
     *  - Updates the internal m_deadline timestamp used for timeout and scheduling checks.
     *  - Commonly assigned when a task is scheduled for delayed execution via assignTaskDelayed().
     *  - Ensures the scheduler can accurately determine task expiration or priority.
     */
	void setDeadline(const MOD_CHRONO_TIME_POINT&);

	/*
	 * Returns the remaining time (in milliseconds) before this task reaches its deadline.
	 *
	 * @param[in] N/A
	 * @param[out] <uint64_t> Remaining time before deadline.
	 */
	uint64_t timeUntilDeadline() const;

	/*
	 * Checks whether the task has expired (missed its deadline).
	 *
	 * @param[in] N/A
	 * @param[out] <bool> True if current time exceeds deadline, false otherwise.
	 */
	MOD_FORCE_INLINE bool isExpired() const
	{
		return (m_deadline <= std::chrono::steady_clock::now());
	}

	/*
     * Assigns a callable job (WORK_FUNC) to this ModBusTask instance.
     *
     * @param[in] job  The Modbus job or function to be executed by this task.
     * @param[out] N/A
     *
     * @details
     *  - Stores the provided callable into the internal m_job field.
     *  - Typically used during task initialization or task reuse within a thread pool.
     *  - The job will be executed when execute() is called by ModBusThread or ModBusWorker.
     */
	void setWork(const WORK_FUNC&);

	/*
	 * Executes the assigned Modbus job synchronously.
	 *
	 * @param[in] N/A
	 * @param[out] N/A
	 */
	void execute();

private:
	/* The callable Modbus job (WORK_FUNC) to be executed */
	WORK_FUNC m_job{ nullptr };
	/* The absolute time point when the job must be executed or considered expired */
	MOD_CHRONO_TIME_POINT m_deadline;
};