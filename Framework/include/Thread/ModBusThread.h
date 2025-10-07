#pragma once
#include <Core/pch.h>
#include <Common/ModBusDef.h>

// Include Qt Framework QThread in ModBusThread internally -> Prevent another service can create QThread by itself
#include <QThread>

/*
 * ModBusThread
 * ------------
 * A dedicated thread wrapper used within the Modbus application to isolate
 * backend processing and timer execution from the main (UI) thread.
 *
 * Responsibilities:
 *  - Encapsulates a QThread instance, providing a managed execution context
 *    for Modbus-related objects (e.g., ModBusTimer, ModBusTimerMonitor).
 *  - Ensures Modbus operations run asynchronously without blocking the UI.
 *  - Offers a controlled lifecycle for starting, stopping, and monitoring
 *    Modbus worker tasks.
 *
 * Design notes:
 *  - Inherits from QThread (or manages a QThread internally) to leverage Qt’s
 *    event loop and queued connection mechanisms.
 *  - Acts as the execution domain for Modbus components that rely on timers,
 *    signals/slots, or asynchronous I/O.
 *  - Typically used by ModBusTimerMonitor to host timers in a safe,
 *    thread-isolated environment.
*/

class ModBusTask;
class MOD_API ModBusThread : public QThread
{
	Q_OBJECT
public:
	ModBusThread(const ecModBusThreadId&, QObject* _parent=nullptr);
	virtual ~ModBusThread();

	MOD_FORCE_INLINE ecModBusThreadId getThreadId() const;
	bool registerObject(QObject*);
	/*
     * ModBusThread::assignTask assigns a new task to this ModBusThread for immediate execution.
     *
     * @tparam F    Callable type (function, lambda, or functor) representing the job to execute.
     * @tparam Args Variadic template parameters representing arguments forwarded to the callable.
     *
     * @param[in] f       The callable (function or lambda) to be executed by this thread.
     * @param[in] args... The list of arguments to be passed into the callable.
     *
     * @note
     *  - This method is typically used to enqueue short-lived Modbus jobs that should start immediately.
     *  - Execution occurs within the ModBusThread's event loop context.
     *  - Safe to call from any thread; the actual callable will run in this thread's context.
     *
     * @see ModBusThread::assignTaskDelayed()
    */
	template <typename F, typename... Args>
	void assignTask(F&&, Args&&...);

    /*
     * ModBusThread::assignTaskDelayed assigns a new task to this ModBusThread for delayed execution.
     *
     * @tparam F    Callable type (function, lambda, or functor) representing the job to execute.
     * @tparam Args Variadic template parameters representing arguments forwarded to the callable.
     *
     * @param[in] delayMs  The delay interval (in milliseconds) before task execution.
     * @param[in] f        The callable (function or lambda) to be executed.
     * @param[in] args...  The list of arguments to be passed into the callable.
     *
     * @note
     *  - Uses a ModBusTimer as a scheduling mechanism bound to this thread’s event loop.
     *  - Execution occurs entirely within the ModBusThread context; does not block the caller thread.
     *
     * @see ModBusThread::assignTask()
    */
	template <typename F, typename... Args>
	void assignTaskDelayed(const uint64_t&, F&&, Args&&...);

protected:
    /*
     * Main event loop handler for ModBusThread, triggered periodically by ModBusTimer.
     *
     * @param[in] N/A
     * @param[out] N/A
     *
     * @details
     *  - This method is invoked automatically whenever the internal ModBusTimer times out.
     *  - It serves as the primary execution loop for polling, scheduling, and dispatching queued tasks.
     *  - If the task queue is empty, the function returns immediately without blocking.
     *  - If tasks are pending, it pops and executes them sequentially in the thread's own context.
     *
     * @note
     *  - Acts as a periodic scheduler ensuring ModBusThread remains responsive to queued tasks.
     *  - Should not be called directly from outside the ModBusThread context.
     *  - Designed to operate asynchronously without interfering with Modbus I/O operations.
    */
    void mainLoop();

    /*
     * Executes a single Modbus-related task in the context of this thread.
     *
     * @param[in] job The Modbus job (callable) to execute, represented by a WORK_FUNC object.
     * @param[out] <bool> Result of task execution (true if job executed successfully, false otherwise).
     * @param[out] <std::string> Status message providing details of the execution result or failure cause.
     *
     * @details
     *  - This method is typically called internally by mainLoop() or ModBusThreadMonitor.
     *  - It provides an isolated execution scope for a single Modbus operation.
     *  - Handles exceptions or runtime errors within the job, preventing thread termination on failure.
     *
     * @note
     *  - Execution is synchronous within this thread’s context, ensuring thread-safe Modbus access.
     *  - Can be extended to include timing metrics, error recovery, or task retries.
     *  - Should not be invoked directly by external modules; prefer assignTask() or assignTaskDelayed().
     *
     * @see assignTask(), assignTaskDelayed(), mainLoop()
    */
    void doTask(const std::shared_ptr<ModBusTask>&);

private:
	ecModBusThreadId m_threadId;
	std::queue<std::shared_ptr<ModBusTask>> m_taskQueue;
};