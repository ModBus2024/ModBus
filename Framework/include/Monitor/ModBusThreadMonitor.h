#pragma once
#include <Core/pch.h>
#include <Thread/ModBusThread.h>

/*
 * ModBusThreadMonitor
 * -------------------
 * Singleton class that manages all ModBusThread (QThread-based) instances used in the Modbus application.
 *
 * Responsibilities:
 *  - Centralized creation, destruction, and access to ModBusThread objects.
 *  - Control operations such as start, suspend/resume (policy-based), requestInterruption, quit, and join/wait.
 *  - Applies uniform thread policies (priority, affinity, names, restart strategy) across the system.
 *  - Routes lifecycle signals (started, finished, error) for observability and diagnostics.
 *
 * Design notes:
 *  - Acts as a proxy/wrapper for all ModBusThread instances, which are kept private
 *    inside the monitor.
 *  - Identifies threads by ecModBusThreadId, ensuring type-safe access and control.
 *  - Provides thread-safe APIs; uses Qt signals/slots to coordinate operations with QThread event loops.
 *  - Encapsulates details like requestInterruption/quit/wait and optional pause/resume mechanisms
 *    (e.g., via condition variables or event-loop gating) behind a consistent interface.
 *
 * Purpose:
 *  - This class encapsulates thread management in ModbusApp, improving maintainability,
 *  - Avoiding redundant code and race-prone ad hoc control, and enforcing consistent threading
 *    behavior (priority, affinity, lifecycle) across the system.
 */

class MOD_API ModBusThreadMonitor : public QObject
{
public:
	virtual ~ModBusThreadMonitor();
	static ModBusThreadMonitor* getInstance();

    /**
     * @brief Assign (move) an existing QObject to the thread identified by @p id.
     *
     * @details
     *  - Calls QObject::moveToThread(targetThread) in a safe, predictable way.
     *  - If @p obj already lives on the target thread, this is a no-op and returns true.
     *  - Optionally schedules an initialization callback to run on the target thread’s event loop
     *    after the move, via Qt::QueuedConnection.
     *
     * @param[in]   obj              The QObject to move. Must be non-null.
     * @param[in]   id               Logical thread identifier.
     * @return      bool             true on success; false if obj is null, thread unavailable, or move failed.
     *
     * @note The monitor does not take ownership of @p obj; your code remains responsible for its lifetime.
     *
     * @thread-safety
     *  Safe to call from any thread. The move is executed immediately (synchronously) in caller’s context,
     *  and the @p onThreadInit runs asynchronously on the target thread.
     */
    bool registerObject(QObject*, const ecModBusThreadId&);

    /*
     * ModBusThreadMonitor::assignTask routes a callable to a specific ModBusThread
     * for **immediate** execution on that thread’s event loop.
     *
     * @tparam F     Callable type (free function, lambda, functor, or pointer-to-member).
     * @tparam Args  Variadic parameters forwarded to the callable.
     *
     * @param[in] _threadId  Logical target thread id (must be within valid range).
     * @param[in] _callable  The callable to execute on the target thread.
     * @param[in] _args...   Arguments forwarded to @_callable. For member function
     *                       pointers, the first argument must be the target object.
     *
     * @return bool
     *   - true  : Task was accepted and queued to the target thread.
     *   - false : Invalid @_threadId, thread not found, or target thread pointer is null.
     *
     * @note
     *  - Safe to call from any thread; the job runs in the **target thread’s** Qt event loop.
     *  - The monitor performs only routing; lifetime of captured objects is the caller’s responsibility.
     *    Prefer value captures, `QPointer`, or `std::weak_ptr` when appropriate.
     *  - Overloaded member functions may require an explicit static_cast to disambiguate.
     *
     * @see ModBusThreadMonitor::assignTaskDelayed()
    */
	template <typename F, typename... Args>
    bool assignTask(const ecModBusThreadId& _threadId, F&& _callable, Args&&... _args)
    {
        bool bRtn = true;
        if ((_threadId <= ecModBusThreadId::NONE) || (_threadId >= ecModBusThreadId::MAX))
        {
            MODBUSLOG_ERROR("ThreadId: %d is INVALID! Failed to assign task!", static_cast<int32_t>(_threadId));
            bRtn = false;
        }
        else
        {
            if (m_threads.find(_threadId) == m_threads.end())
            {
                MODBUSLOG_ERROR("Cannot find thread have Id: %d! Falied to assign task!", static_cast<int32_t>(_threadId));
                bRtn = false;
            }
            else
            {
                if (m_threads[_threadId])
                {
                    MODBUSLOG_INFO("Assigned task successfully into Thread (Id: %d)!", static_cast<int32_t>(_threadId));
                    m_threads[_threadId]->assignTask(std::forward<F>(_callable), std::forward<Args...>(_args));
                }
                else
                {
                    MODBUSLOG_ERROR("Thread Id: %d is NULL! Failed to assign task!", static_cast<int32_t>(_threadId));
                    bRtn = false;
                }
            }
        }
        return bRtn;
    }

    /*
     * ModBusThreadMonitor::assignTaskDelayed schedules a callable to run **once after a delay**
     * on a specific ModBusThread’s event loop.
     *
     * @tparam F     Callable type (free function, lambda, functor, or pointer-to-member).
     * @tparam Args  Variadic parameters forwarded to the callable.
     *
     * @param[in] _threadId  Logical target thread id (must be within valid range).
     * @param[in] _delayMs   Delay in milliseconds before invoking the callable.
     * @param[in] _callable  The callable to execute after the delay.
     * @param[in] _args...   Arguments forwarded to @_callable. For member function
     *                       pointers, the first argument must be the target object.
     *
     * @return bool
     *   - true  : Task was accepted and scheduled on the target thread.
     *   - false : Invalid @_threadId, thread not found, or target thread pointer is null.
     *
     * @details
     *  - The monitor uses a thread-affine scheduling mechanism (e.g., a per-thread single-shot)
     *    so the callable executes **in the target thread** after @_delayMs.
     *  - Non-blocking: the calling thread returns immediately.
     *
     * @note
     *  - Requires the target thread to have a running event loop when the delay elapses.
     *  - Ensure captured objects outlive the scheduled run time; use value captures or safe
     *    weak references (`QPointer`, `std::weak_ptr`) to avoid use-after-free.
     *
     * @see ModBusThreadMonitor::assignTask()
    */
	template <typename F, typename... Args>
    bool assignTaskDelayed(const ecModBusThreadId& _threadId, const uint64_t& _delayMs, F&& _callable, Args&&... _args)
    {
        bool bRtn = true;
        if ((_threadId <= ecModBusThreadId::NONE) || (_threadId >= ecModBusThreadId::MAX))
        {
            MODBUSLOG_ERROR("ThreadId: %d is INVALID! Failed to assign task!", static_cast<int32_t>(_threadId));
            bRtn = false;
        }
        else
        {
            if (m_threads.find(_threadId) == m_threads.end())
            {
                MODBUSLOG_ERROR("Cannot find thread have Id: %d! Falied to assign task!", static_cast<int32_t>(_threadId));
                bRtn = false;
            }
            else
            {
                if (m_threads[_threadId])
                {
                    MODBUSLOG_INFO("Assigned task successfully into Thread (Id: %d)!", static_cast<int32_t>(_threadId));
                    m_threads[_threadId]->assignTaskDelayed(_delayMs, std::forward<F>(_callable), std::forward<Args...>(_args));
                }
                else
                {
                    MODBUSLOG_ERROR("Thread Id: %d is NULL! Failed to assign task!", static_cast<int32_t>(_threadId));
                    bRtn = false;
                }
            }
        }
        return bRtn;
    }

protected:
    /**
     * @brief Create ModBusThread associated with a given thread ID.
     *
     * @details
     *  - Lazily creates the ModBusThread on first access.
     *  - The monitor owns the returned ModbusThread; do not delete it.
     *  - If creation fails (rare), returns nullptr.
     *
     * @param[in]  id                 Logical thread identifier.
     * @return     ModBusThread*      Pointer to the managed thread for @p id, or nullptr if not available.
     *
     * @thread-safety
     *  Thread-safe. Internally synchronized.
     */
    ModBusThread* createThread(const ecModBusThreadId&);

private:
	ModBusThreadMonitor();
	static ModBusThreadMonitor* m_pInstance;

    /**
     * @brief Storage for all managed ModBusThread instances, indexed by logical thread id.
     *
     * @details
     *  - Key:   ecModBusThreadId — a strongly typed identifier for each logical thread in the Modbus app.
     *  - Value: ModBusThread* — the monitor-owned thread controller/wrapper (non-null after successful creation).
     *
     *  Ownership & lifetime:
     *   - The ModBusThreadMonitor is the sole owner of the ModBusThread* values stored here.
     *   - Creation is typically lazy: an entry is inserted on first request for a given id.
     *   - Destruction occurs when the monitor shuts down (e.g., in its destructor or an explicit shutdown()),
     *     at which point all ModBusThread objects are stopped/joined (if running) and deleted.
     *
     *  Lookup semantics:
     *   - Average O(1) access/insert/erase due to std::unordered_map.
     *   - Each id is unique; at most one ModBusThread* per ecModBusThreadId.
     */
	std::unordered_map<ecModBusThreadId, ModBusThread*> m_threads;
};