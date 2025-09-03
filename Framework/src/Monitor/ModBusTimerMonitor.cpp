#include <Monitor/ModBusTimerMonitor.h>
#include <Timer/ModBusTimer.h>
#include <Common/ModBusDef.h>
#include <Common/ModBusLoggerDef.h>

ModBusTimerMonitor* ModBusTimerMonitor::m_pInstance = nullptr;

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
    // Create BackEnd/Timer Thread
    m_pTimerThread = new(std::nothrow) QThread();
    m_pBackendThread = new(std::nothrow) QThread();
    if (!m_pTimerThread || !m_pBackendThread)
    {
        MODBUSLOG_ERROR("Failed to allocate Timer/Backend Thread! Throw Exception!");
        // Throw bad allocate exception in case Beckend/Timer thread be allocated fail
        throw std::bad_alloc();
    }

    // Start BackEnd/Timer Thread
    m_pTimerThread->start();
    m_pBackendThread->start();
}

ModBusTimerMonitor::~ModBusTimerMonitor()
{
    MODBUSLOG_WARNING("[Singleton] Destroyed ModBusTimerMonitor Instance!!");

    MODBUSLOG_WARNING("Quit and Clean Timer Thread!");
    // Quit and wait Timer Thread finished
    m_pTimerThread->quit();
    m_pTimerThread->wait();
    MODBUSLOG_WARNING("Quit and Clean BackEnd Thread!");
    // Quit and wait Backend Thread finished
    m_pBackendThread->quit();
    m_pBackendThread->wait();

    // Destroy all timers
    destroyAllTimer();
}

bool ModBusTimerMonitor::checkTimerActive(const uint32_t& _timerId)
{
    bool bRtn = true;

    // Get Searching container
    auto& searchMap = (_timerId < static_cast<uint32_t>(ecModBusTimerId::MAX)) ? m_mainTimers : m_tempTimers;
    // Find TimerId in Searching Container
    ModBusTimer* pTimer = searchMap[_timerId];

    // Checking
    if (pTimer)
    {
        MODBUSLOG_WARNING("ModBusTimer (Id: %d) is not active!", static_cast<int>(_timerId));
        bRtn = false;
    }
    else
    {
        std::string timerName = (_timerId < static_cast<uint32_t>(ecModBusTimerId::MAX)) ? "Main Timer" : "Temporary Timer";
        MODBUSLOG_INFO("ModBusTimer (Id: %d) is activating as %s!", static_cast<int>(_timerId), timerName.c_str());
    }

    return bRtn;
}

bool ModBusTimerMonitor::checkTimerRunning(const uint32_t& _timerId)
{
    bool bRtn = true;
    // Get Searching container
    auto& searchMap = (_timerId < static_cast<uint32_t>(ecModBusTimerId::MAX)) ? m_mainTimers : m_tempTimers;
    ModBusTimer* pTimer = searchMap[_timerId];
    if (pTimer)
    {
        return pTimer->isRunning();
    }
    else
    {
        MODBUSLOG_WARNING("ModBusTimer (Id: %d) is not active!", static_cast<int>(_timerId));
        bRtn = false;
    }
    return bRtn;
}

uint32_t ModBusTimerMonitor::getActiveTimerCount() const
{
    return m_timerCount;
}

uint32_t ModBusTimerMonitor::getActiveTempTimerCount() const
{
    return m_tmpTimerCount;
}

bool ModBusTimerMonitor::createTimer(const ecModBusTimerId& _timerId, const int& _delay, const int& _timeout, const TIMEOUT_FUNC& _pCallBack)
{
    bool bRtn = true;
    ModBusTimer* pTimer = nullptr;
    try
    {
        pTimer = new(std::nothrow) ModBusTimer(_timerId, _pCallBack, _delay, _timeout);
    }
    catch (const std::bad_alloc& _ex)
    {
        MODBUSLOG_ERROR("Failed to create ModBusTimer (Id: %d) - Message: %s", static_cast<int>(_timerId), _ex.what());
        bRtn = false;
    }
    catch (const std::string& _msg)
    {
        MODBUSLOG_ERROR("Failed to create ModBusTimer (Id: %d) - Message: %s", static_cast<int>(_timerId), _msg.c_str());
        bRtn = false;
    }

    if (bRtn)
    {
        // Handle ModBusTimer after created successfully
    }
    else return bRtn;
}
