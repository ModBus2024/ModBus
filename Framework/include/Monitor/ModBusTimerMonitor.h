#pragma once
#include <Core/pch.h>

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
class ModBusTimer;
class ModBusTimerMonitor
{
public:
    virtual ~ModBusTimerMonitor();
    static ModBusTimerMonitor* getInstance();

    // Basic functions
    bool checkTimerActive(const uint32_t&);                                              // Check if specified ModBusTimer is still active and controlled by ModBusTimerMonitor
    MOD_FORCE_INLINE uint32_t getActiveTimerCount() const;                                      // Get number of Main-Timers are activating
    MOD_FORCE_INLINE uint32_t getActiveTempTimerCount() const;                                  // Get number of Temp-Timers are activating
    MOD_FORCE_INLINE bool checkTimerRunning(const uint32_t&);                            // Check if specified ModBusTimer is running

    // Controlling functions
    bool createTimer(const ecModBusTimerId&, const int&, const int&, const TIMEOUT_FUNC&);
    bool createTempTimer(const uint32_t&);
    void destroyTimer(const ecModBusTimerId&);
    void destroyAllTimer();
    void startTimer(const ecModBusTimerId&);
    void stopTimer(const ecModBusTimerId&);
    void pauseTimer(const ecModBusTimerId&);
    void resumeTimer(const ecModBusTimerId&);
    void refreshTimer(const ecModBusTimerId&, const int&, const int&);
    void restartTimer(const ecModBusTimerId&, const int&, const int&);

private:
    /*
     * m_pTimerThread/m_pBackendThread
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
     *  - This thread just created as temporary to test, it will be created and handled by ModBusThreadMonitor later.
    */
    QThread* m_pTimerThread{nullptr};
    QThread* m_pBackendThread{nullptr};

private:
    ModBusTimerMonitor();
    static ModBusTimerMonitor* m_pInstance;
    uint32_t m_tmpTimerCount{0};
    uint32_t m_timerCount{0};

    /*
     * Main Timer collection -> Long term timers (LifeTime: Until program terminated)
     * @param[key] Key of Main Timer collection is an ecModBusTimerId (Which is valid Timer ID defined in ModBusDef.h)
    */
    std::unordered_map<uint32_t, ModBusTimer*> m_mainTimers;
    /*
     * Temporary Timer collection -> Short term timers (Maybe destroyed after finished its work: In one/or more timeout cycle)
     * @param[key] Key of Temporary Timer collection is an integer
     * Temp Timer Id count base on ModBusTimerMonitor::m_tmpTimerCount
    */
    std::unordered_map<uint32_t, ModBusTimer*> m_tempTimers;
};
