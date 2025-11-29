#include <Monitor/ModBusTimerMonitor.h>
#include <Monitor/ModBusThreadMonitor.h>
#include <Timer/ModBusTimer.h>
#include <Common/ModBusLoggerDef.h>
#include <CoMod.h> // Include Utilities

ModBusTimerMonitor* ModBusTimerMonitor::m_pInstance = nullptr;
bool operator<(ecModBusTimerId _a, ecModBusTimerId _b)
{
    return static_cast<int>(_a) < static_cast<int>(_b);
}

ModBusTimerMonitor* ModBusTimerMonitor::getInstance()
{
    if (!m_pInstance)
    {
        try
        {
            // Try to create new ModBusTimerMonitor instance
            m_pInstance = new ModBusTimerMonitor();
        }
        catch (...)
        {
            // Catch everything -> Return NULL
            return nullptr;
        }
    }
    return m_pInstance;
}

ModBusTimerMonitor::ModBusTimerMonitor()
{
    MODBUSLOG_INFO("[Singleton] Created new ModBusTimerMonitor Instance!!");
}

ModBusTimerMonitor::~ModBusTimerMonitor()
{
    MODBUSLOG_WARNING("[Singleton] Destroyed ModBusTimerMonitor Instance!!");

    // Destroy all timers
    destroyAllTimer();
}

std::pair<ModBusTimerMonitor::eTimerMonitorCode, ModBusTimer*> ModBusTimerMonitor::checkTimer(const int32_t& _timerId)
{
    eTimerMonitorCode rtnCode = E_OK;

    // Get Searching container
    auto& searchMap = (_timerId < static_cast<int32_t>(ecModBusTimerId::MAX)) ? m_mainTimers : m_tempTimers;
    // Find TimerId in Searching Container
    ModBusTimer* pTimer = searchMap[_timerId];

    // Checking
    if (!pTimer)
    {
        MODBUSLOG_WARNING("ModBusTimer (Id: %d) is not active!", _timerId);
        rtnCode = E_TIMER_NOT_ACTIVE;
    }
    else
    {
        std::string timerName = (_timerId < static_cast<int32_t>(ecModBusTimerId::MAX)) ? "Main Timer" : "Temporary Timer";
        MODBUSLOG_INFO("ModBusTimer (Id: %d) is activating as %s!", _timerId, timerName.c_str());

        // Check timer is running or not
        rtnCode = pTimer->isRunning() ? E_TIMER_RUNNING : E_TIMER_NOT_RUNNING;
    }

    return { rtnCode, pTimer };
}

int32_t ModBusTimerMonitor::getActiveTimerCount() const
{
    return m_timerCount;
}

int32_t ModBusTimerMonitor::getActiveTempTimerCount() const
{
    return m_tmpTimerCount;
}

bool ModBusTimerMonitor::createTimer(const int32_t& _timerId, const int& _delay, const int& _timeout, const TIMEOUT_FUNC& _pCallBack, const ecModBusThreadId& _threadId)
{
    if ((_timerId == static_cast<int32_t>(ecModBusTimerId::NONE)) || (_timerId == static_cast<int32_t>(ecModBusTimerId::MAX)))
    {
        // Invalid TimerId -> Abort
        MODBUSLOG_WARNING("Failed to create ModBusTimer! Invalid TimerId: %d!", _timerId);
        return false;
    }

    bool bRtn = true;

    /* Check if Timer is Temporary Timer or Main Timer */
    bool bIsTemp = false;
    if (_timerId > static_cast<int32_t>(ecModBusTimerId::MAX))
    {
        // If new Timer want to create is temporary
        if (m_tempTimers.size() == 100)
        {
            // Abort if number of Temporary Timer reached 100
            MODBUSLOG_WARNING("Temporary Timer count reached Maximum 100! Aborting...");
            return false;
        }

        // Set flag show that this Timer is Temporary
        bIsTemp = true;
    }

    /* Need to add mutex here to prevent data races with CleanTimer process */
    std::lock_guard<std::mutex> lock(m_cleanTimerLock);

    /* Find mapping collection */
    auto& storedMap = (bIsTemp) ? m_tempTimers : m_mainTimers;

    /* Check Timer exist or not */
    if (storedMap.find(_timerId) != storedMap.end())
    {
        // If Timer already exist -> Abort
        MODBUSLOG_INFO("Timer with Id: %d already exist! Abort!", _timerId);
        return true;
    }

    /* Start to create new ModBusTimer */
    ModBusTimer* pTimer = nullptr;
    try
    {
        // Try to create new ModBusTimer with specified Timerid, CallBack Func, Delay, timeoute value
        pTimer = new(std::nothrow) ModBusTimer(_timerId, _pCallBack, _delay, _timeout);
    }
    // Catch Bad Allocated
    catch (const std::bad_alloc& _ex)
    {
        MODBUSLOG_ERROR("Failed to allocated ModBusTimer (Id: %d) - Message: %s", _timerId, _ex.what());
        bRtn = false;
    }
    // Catch Initialize failed
    catch (const std::string& _msg)
    {
        MODBUSLOG_ERROR("Failed to create ModBusTimer (Id: %d) - Message: %s", _timerId, _msg.c_str());
        bRtn = false;
    }
    // Catch unknown exception
    catch (...)
    {
        MODBUSLOG_ERROR("Failed to create ModBusTimer (Id: %d) - UNKNOWN Exception thrown!", _timerId);
        bRtn = false;
    }

    if (bRtn)
    {
        /* Handle ModBusTimer after created successfully */
        if (_threadId != ecModBusThreadId::MAX)
        {
            // Move Timer instance to its owner Thread if ThreadId is not ecModBusThreadId::MAX
            MODBUSLOG_INFO("Move Timer to Thread (Id: %d)!", static_cast<int32_t>(_threadId));
            const bool bRes = ModBusThreadMonitor::getInstance()->registerObject(pTimer, _threadId);
            if (bRes)
            {
                // Set new owner threadId if move thread owner successfully
                pTimer->setOwnerThreadId(_threadId);
            }
            else MODBUSLOG_WARNING("Failed to move Timer (Id: %d) to Thread (Id: %d)!", _timerId, static_cast<int32_t>(_threadId));
        }

        // Assign new Timer to specified stored map
        storedMap[_timerId] = pTimer;
        // Register Cleanning callback to clean Timer after it trully destroyed
        pTimer->setCleanCallBack(std::bind(&ModBusTimerMonitor::cleanTimer, this, std::placeholders::_1));
    }
    else
    {
        // If ModBusTimer create failed -> Dump failed log
        MODBUSLOG_WARNING("Failed to create ModBusTimer (Id: %d)!", _timerId);
    }

    return bRtn;
}

void ModBusTimerMonitor::destroyTimer(const int32_t& _timerId)
{
    auto [code, pTimer] = checkTimer(_timerId);
    if (code == E_TIMER_NOT_ACTIVE)
    {
        // Return if Timer is not exist
        MODBUSLOG_DEBUG("ModBusTimer id: %d is not exist! Abort!", _timerId);
        return;
    }

    if (code == E_TIMER_RUNNING)
    {
        // Stop Timer if it is running
        MODBUSLOG_WARNING("ModBusTimer id: %d is running! Stopping Timer!", _timerId);
        // Stop ModBusTimer in its owner Thread
        QMetaObject::invokeMethod(pTimer, &ModBusTimer::stopTimer, Qt::QueuedConnection);
    }

    /* Destroy timer through deleteLater macro
     * Schedules safe, thread-affine deletion of pTimer.
     * Using QMetaObject::invokeMethod(..., &QObject::deleteLater, Qt::QueuedConnection) to posts a DeferredDelete event to pTimer’s own thread.
     * The object is destroyed that thread’s next event-loop iteration (not immediately). 
     * The raw pointer isn’t auto-null; Treat it as invalid after this call (use QPointer if need to track it). 
    */
    QMetaObject::invokeMethod(pTimer, &QObject::deleteLater, Qt::QueuedConnection);
}

void ModBusTimerMonitor::cleanTimer(const int32_t& _timerId)
{
    /* This method need added mutex to prevent data races when multi ModBusTimer deallocated at the same time */
    /* No need to check _timerId here because: If this function called, then TimerId is already valid */
    std::lock_guard<std::mutex> lock(m_cleanTimerLock);

    // Remove Timer Pointer from specified container
    MODBUSLOG_DEBUG("Cleaning ModBusTimer Id: %d!", _timerId);

    const bool bIsMainTimer = (_timerId < static_cast<int32_t>(ecModBusTimerId::MAX));
    auto& storedMap = (bIsMainTimer) ? m_mainTimers : m_tempTimers;
    storedMap.erase(_timerId);

    // Push destroyed TimerId to Timer FIFO to reused
    if (!bIsMainTimer)
    {
        MODBUSLOG_INFO("Removed Temp Timer Id: %d from TempTimerList! RollBack TimerId to Queue!", _timerId);
        CoMod::Algorithm::Timer::enqueueTimerId(_timerId);
    }
}

void ModBusTimerMonitor::destroyAllTimer()
{
    MODBUSLOG_WARNING("Destroing all ModBusTimers...!");
    for (auto& iter : m_mainTimers) destroyTimer(iter.first);
    for (auto& iter : m_tempTimers) destroyTimer(iter.first);

    // Make sure all TimerMap is truly cleaned
    std::unordered_map<int32_t, ModBusTimer*>().swap(m_mainTimers);
    std::unordered_map<int32_t, ModBusTimer*>().swap(m_tempTimers);
}

void ModBusTimerMonitor::startTimer(const int32_t& _timerId)
{
    MODBUSLOG_INFO("TimerMonitor triggered: Starting Timer (Id: %d)....", _timerId);
    auto [code, pTimer] = checkTimer(_timerId);
    if (code != E_TIMER_NOT_ACTIVE)
    {
        // Start Timer
        QMetaObject::invokeMethod(pTimer, &ModBusTimer::startTimer, Qt::QueuedConnection);
    }
    else
    {
        // Skip if Timer is not exist
        MODBUSLOG_ERROR("ModBusTimer (Id: %d) is not active! Abort!", _timerId);
    }
}

void ModBusTimerMonitor::stopTimer(const int32_t& _timerId)
{
    MODBUSLOG_INFO("TimerMonitor triggered: Stopping Timer (Id: %d)....", _timerId);
    auto [code, pTimer] = checkTimer(_timerId);
    if (code != E_TIMER_NOT_ACTIVE)
    {
        // Stop Timer
        QMetaObject::invokeMethod(pTimer, &ModBusTimer::stopTimer, Qt::QueuedConnection);
    }
    else
    {
        // Skip if Timer is not exist
        MODBUSLOG_ERROR("ModBusTimer (Id: %d) is not active! Abort!", _timerId);
    }
}

void ModBusTimerMonitor::pauseTimer(const int32_t& _timerId)
{
    MODBUSLOG_INFO("TimerMonitor triggered: Pausing Timer (Id: %d)....", _timerId);
    auto [code, pTimer] = checkTimer(_timerId);
    if (code != E_TIMER_NOT_ACTIVE)
    {
        // Pause Timer
        QMetaObject::invokeMethod(pTimer, &ModBusTimer::pauseTimer, Qt::QueuedConnection);
    }
    else
    {
        // Skip if Timer is not exist
        MODBUSLOG_ERROR("ModBusTimer (Id: %d) is not active! Abort!", _timerId);
    }
}

void ModBusTimerMonitor::resumeTimer(const int32_t& _timerId)
{
    MODBUSLOG_INFO("TimerMonitor triggered: Resuming Timer (Id: %d)....", _timerId);
    auto [code, pTimer] = checkTimer(_timerId);
    if (code != E_TIMER_NOT_ACTIVE)
    {
        // Resume Timer
        QMetaObject::invokeMethod(pTimer, &ModBusTimer::resumeTimer, Qt::QueuedConnection);
    }
    else
    {
        // Skip if Timer is not exist
        MODBUSLOG_ERROR("ModBusTimer (Id: %d) is not active! Abort!", _timerId);
    }
}

void ModBusTimerMonitor::refreshTimer(const int32_t& _timerId, const int& _delay, const int& _timeout)
{
    MODBUSLOG_INFO("TimerMonitor triggered: Refreshing Timer (Id: %d)....", _timerId);
    auto [code, pTimer] = checkTimer(_timerId);
    if (code != E_TIMER_NOT_ACTIVE)
    {
        // Refresh Timer
        QMetaObject::invokeMethod(pTimer, &ModBusTimer::refreshTimer, Qt::QueuedConnection, _delay, _timeout);
    }
    else
    {
        // Skip if Timer is not exist
        MODBUSLOG_ERROR("ModBusTimer (Id: %d) is not active! Abort!", _timerId);
    }
}

void ModBusTimerMonitor::restartTimer(const int32_t& _timerId, const int& _delay, const int& _timeout)
{
    MODBUSLOG_INFO("TimerMonitor triggered: Restarting Timer (Id: %d)....", _timerId);
    auto [code, pTimer] = checkTimer(_timerId);
    if (code != E_TIMER_NOT_ACTIVE)
    {
        // Restart Timer
        QMetaObject::invokeMethod(pTimer, &ModBusTimer::restartTimer, Qt::QueuedConnection, _delay, _timeout);
    }
    else
    {
        // Skip if Timer is not exist
        MODBUSLOG_ERROR("ModBusTimer (Id: %d) is not active! Abort!", _timerId);
    }
}

void ModBusTimerMonitor::singleShot(const uint32_t& _delayMs, const TIMEOUT_FUNC& _callable, const ecModBusThreadId& _threadId)
{
    if (!_callable)
    {
        MODBUSLOG_ERROR("Callable is NULL! Abort!");
        return;
    }

    // Run callable in specified ModBusThread
    ModBusTimer::singleShot(_delayMs, _callable, _threadId);
}
