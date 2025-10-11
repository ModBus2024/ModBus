#pragma once
#include <Core/pch.h>
#include <Timer/ModBusTimer.h>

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
enum class ecModBusTimerId;
enum class ecModBusThreadId;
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
    /*
     * m_threads
     * -------------
     * These below threads run paralell and asyn with Main thread (Which QApplication live in)
     *
     * Responsibilities:
     *  - Execute new looper that run separated with Main Thread (With handled UI's event)
     *  - Keep all ModBusTimers created run and alive in these thread's looper
     *
     * Purpose:
     *  - Avoid bottle neck if there are many timers created with short timeout intervals and run paralell with Main Thread
     *  - Increase performance for ModBus Application due to reduce waiting event Queue
     *  - m_timerThread is used for Event Timers in ModBus Application (Which is support for Service/Backup/Life-Check, ...)
     *  - m_backendThread is used for ModBus' event loop (Which run Modbus's Event Dispatching)
     *
     * Design notes:
     *  - This thread map just created as temporary to test, it will be created and handled by ModBusThreadMonitor later.
    */
    std::unordered_map<ecModBusThreadId, QThread*> m_threads;

    int32_t generateTemporaryTimerId();

private:
    ModBusTimerMonitor();
    static ModBusTimerMonitor* m_pInstance;
    int32_t m_tmpTimerCount{0};
    int32_t m_timerCount{0};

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
    /*
     * Free Timer Id collection -> Id that contained in this collection is free to reuse. 
    */
    std::queue<int32_t> m_reusedId;
};
