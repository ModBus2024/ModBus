#pragma once
#include <Core/pch.h>
#include <Common/ModBusDef.h>
#include <Thread/ModBusThreadDefine.h>

/*
 * ModBusTimerMonitor
 * ------------------
 * Singleton class that manages all ModBusTimer instances used in the Modbus application.
 *
 * Responsibilities:
 *  - Centralized creation, destruction, and access to ModBusTimer objects.
 *  - Control operations such as start, pause, reset, and stop on each timer.
 *  - Provides a single point of management to ensure consistent lifecycle and usage.
 *
 * Design notes:
 *  - Acts as a proxy/wrapper for all ModBusTimer instances, which are kept private
 *    inside the monitor.
 *  - Identifies timers by ecModBusTimerId, ensuring type-safe access and control.
 *  - Keeps timers isolated from external modules while exposing controlled APIs.
 *
 * Purpose:
 *  - This class encapsulates timer management in ModbusApp, improving maintainability,
 *  - Avoiding redundant code, and enforcing consistent timing behavior across the system.
 */

using TIMEOUT_FUNC = std::function<void()>;
enum class ecModBusTimerId;
class ModBusTimer;
class ModBusTimerMonitor : public QObject
{
    Q_OBJECT
public:
    virtual ~ModBusTimerMonitor();
    static ModBusTimerMonitor* getInstance();

    // Basic functions
    MOD_FORCE_INLINE int32_t getActiveTimerCount() const;                                      // Get number of Main-Timers are activating
    MOD_FORCE_INLINE int32_t getActiveTempTimerCount() const;                                  // Get number of Temp-Timers are activating

    // Controlling functions
    bool createTimer(const int32_t&, const int&, const int&, const TIMEOUT_FUNC&, const ecModBusThreadId&);
    void destroyTimer(const int32_t&);
    void destroyAllTimer();

    /*
    * These below methods will use QMetaObject system to call ModBusTimer's method in where it lives
    * Type: Qt::QueuedConnection
    * Slot call is always put in the receiver’s event loop queue.
    * Guarantees execution in the receiver’s thread (if it has an event loop running).
    * ✅ Safe for cross-thread calls.
    * ----------------------------------------------------------------------------------------------------
    * QMetaObject::invokeMethod(QObject *context, Functor &&function,
    *                                   Qt::ConnectionType type, Args &&... arguments)
    *
    * What:
    *   Schedules or immediately executes a callable (functor/lambda/function object)
    *   to run in the thread associated with `context` (its QObject thread affinity),
    *   using the specified connection type.
    *
    * Purpose:
    *   - Hop work safely across threads without defining a QObject slot.
    *   - Ensure `function` runs in `context`'s thread (for queued/auto connections),
    *             e.g., offload to a worker thread or marshal back to the GUI thread.
    *
    * Parameters:
    *   - context : Target QObject whose thread affinity determines where `function` runs.
    *                       Must remain alive until invocation; for queued calls, destruction of
    *                       `context` before delivery cancels the invocation.
    *   - function: Callable to execute. May capture state (by value is safest for queued).
    *   - type : Connection policy:
    *            * Qt::AutoConnection     → Direct if same thread, Queued otherwise.
    *            * Qt::QueuedConnection   → Always post to `context`'s event loop (async).
    *            * Qt::BlockingQueuedConnection → Caller blocks until completion (must be different threads and event loop running).
    *            * Qt::DirectConnection   → Run immediately in the caller's thread (no thread hop).
    *   - arguments: Parameters forwarded to `function`. For queued calls, they are copied/moved into the posted event; prefer value types or implicitly shared Qt types.
    *
    * Return:
    *   - true  : Invocation was performed or successfully enqueued.
    *   - false : Could not invoke (e.g., null `context`, destroyed before posting, or invalid combination).
    *
    * Requirements & Notes:
    *   - For queued/auto (cross-thread), `context`'s thread must have an active event loop.
    *   - Avoid passing references/pointers that may dangle before the queued call executes.
    *   - For `Qt::BlockingQueuedConnection`, do NOT call from the same thread as `context` (would deadlock); the receiver’s event loop must be running.
    *   - Unlike the SIGNAL/SLOT string-based overloads, this functor-based version does not require meta-type registration of argument types; however, they still must be copy/move constructible for queued delivery.
    *   - This is ideal for dispatching small tasks (timers, I/O callbacks, state updates) to the correct thread without exposing public slots.
    *
    * Example:
    *   // Execute code in workerObj's thread, asynchronously:
    *   QMetaObject::invokeMethod(workerObj,[id]{ do work for id in worker thread ;},
    *                                       Qt::QueuedConnection, someId);
    *
    *   // Marshal back to the GUI thread and wait until it finishes:
    *   QMetaObject::invokeMethod(qApp,  // qApp lives in the GUI thread
    *                              [this] { updateUiSafely(); },
    *                              Qt::BlockingQueuedConnection);
    */
    void startTimer(const int32_t&);
    void stopTimer(const int32_t&);
    void pauseTimer(const int32_t&);
    void resumeTimer(const int32_t&);
    void refreshTimer(const int32_t&, const int&, const int&);
    void restartTimer(const int32_t&, const int&, const int&);

    /*
     * ModBusTimerMonitor::singleShot schedules a one-time callable to run after a delay,
     * optionally on a specified Modbus thread.
     *
     * @param[in] _delayMs   Delay in milliseconds before invoking the callable.
     * @param[in] _callable  The function/lambda to invoke once the delay elapses
     *                       (alias: TIMEOUT_FUNC, expected signature: void()).
     * @param[in] _threadId  Target thread affinity. If omitted or set to
     *                       ecModBusThreadId::MAX, the callable runs on the
     *                       **caller’s thread**. Otherwise, it runs on the event
     *                       loop of the specified Modbus thread.
     *
     * @details
     *  - Executes the callable **exactly once** after `_delayMs`.
     *  - If `_threadId != ecModBusThreadId::MAX`, the monitor ensures the callback
     *    is delivered on that thread’s event loop (using an internal ephemeral
     *    single-shot timer). The ephemeral timer is auto-cleaned after firing and
     *    any temporary TimerId used is recycled.
     *  - If `_threadId == ecModBusThreadId::MAX` (default), the callback is
     *    scheduled on the **calling thread’s** event loop (i.e., no cross-thread
     *    hop). This requires the caller’s thread to have a running event loop.
     *  - The callable must be **non-throwing**; exceptions are not propagated
     *    across thread boundaries. If exceptions are possible, handle them inside
     *    `_callable`.
     *
     * @note
     *  - Thread-safe to call from any thread; internal synchronization is provided.
     *  - The target thread must have a running event loop at the time the shot is
     *    due. If the loop is not running (e.g., thread is blocked or stopped),
     *    delivery will be delayed or skipped depending on shutdown policy.
     *  - The monitor does **not** keep a persistent timer for this API; it uses a
     *    short-lived, internal single-shot timer solely to deliver the callback.
     *
     * @see ModBusTimerMonitor::createTimer(), TimerMonitor::destroy(), ModBusThreadMonitor
    */
    void singleShot(const uint32_t&, const TIMEOUT_FUNC&, const ecModBusThreadId& _threadId = ecModBusThreadId::MAX);

protected:
    /*
     * ModBusTimerMonitor code
    */
    enum eTimerMonitorCode
    {
        E_ERROR = -2,
        E_TIMER_NOT_ACTIVE,
        E_OK = 0,
        E_TIMER_NOT_RUNNING,
        E_TIMER_RUNNING
    };
    std::pair<eTimerMonitorCode, ModBusTimer*> checkTimer(const int32_t&);                                              // Check if specified ModBusTimer is still active and controlled by ModBusTimerMonitor

private:
    /* Private methods */
    ModBusTimerMonitor();
    void cleanTimer(const int32_t&);

    /* Attributes */
    static ModBusTimerMonitor* m_pInstance;
    int32_t m_tmpTimerCount{0};
    int32_t m_timerCount{0};
    std::mutex m_cleanTimerLock;

    /*
     * Main Timer collection -> Long term timers (LifeTime: Until program terminated)
     * @param[key] Key of Main Timer collection is an ecModBusTimerId (Which is valid Timer ID defined in ModBusDef.h)
    */
    std::unordered_map<int32_t, ModBusTimer*> m_mainTimers;
    /*
     * Temporary Timer collection -> Short term timers (Maybe destroyed after finished its work: In one/or more timeout cycle)
     * @param[key] Key of Temporary Timer collection is an integer
     * Temp Timer Id count base on ModBusTimerMonitor::m_tmpTimerCount
    */
    std::unordered_map<int32_t, ModBusTimer*> m_tempTimers;
};
