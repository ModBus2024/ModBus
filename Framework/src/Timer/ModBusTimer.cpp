#include<Timer/ModBusTimer.h>
#include<Common/ModBusLoggerDef.h>

ModBusTimer::ModBusTimer(const int &_timerId, const TIMEOUT_FUNC &_pCallBack, const int &_delay, const int &_timeout) :
    m_timerId(_timerId),
    m_pCallback(_pCallBack),
    m_delay(_delay),
    m_interval(_timeout)
{
    MODBUSLOG_INFO("Creating ModBusTimer -- TimerId: %d -- Delay: %d -- Duration: %d", static_cast<int>(m_timerId), _delay, _timeout);
    int nRetryCount = 0;

    if (!_pCallBack) MODBUSLOG_WARNING("NULL CallBack passed!");

    do
    {
        MODBUSLOG_INFO("Allocate InternalTimer times: %d", ++nRetryCount);
        m_pInternalTimer = new(std::nothrow) QTimer();
        // Slepp for 500ms before retry to allocate internal timer again (In case failure)
        Sleep(500);
    }
    while(!m_pInternalTimer && (nRetryCount < MAX_RETRY));

    if (m_pInternalTimer && m_pCallback)
    {
        onConfigTimer();
    }
    else
    {
        MODBUSLOG_ERROR("Failed to allocate internal timer! Thrown Exception!");
        // Throw bad_alloc exception after 3 times failed to allocate internal timer
        throw(std::bad_alloc);
    }
}

ModBusTimer::~ModBusTimer()
{
    MODBUSLOG_INFO("Destroying ModBusTimer - Id: %d - Free internal timer", static_cast<int>(m_timerId));
    // Free internal timer memory
    MOD_FREE_MEMORY(m_pInternalTimer)
}

void ModBusTimer::onStart()
{
    MODBUSLOG_INFO("Starting Timer -- Id: %d", static_cast<int>(m_timerId));
}

void ModBusTimer::onConfigTimer()
{
    MODBUSLOG_INFO("Config Timer -- Id: %d", static_cast<int>(m_timerId));
    // Set timer interval
    this->setInterval_milisec(m_interval);
    // Binding CallBack with QTimer::timeout signal
    QObject::connect(m_pInternalTimer, &QTimer::timeout, this, &ModBusTimer::onTimeout);
}

void ModBusTimer::onTimeout()
{
    MODBUSLOG_INFO("ModBusTimer -- Id: %d EXPIRED!", static_cast<int>(m_timerId));
    if (m_pCallback)
    {
        MODBUSLOG_INFO("ModBusTimer -- Id: %d -- Run CallBack", static_cast<int>(m_timerId));
        // Run timed out callback
        m_pCallback();
    }
    else MODBUSLOG_ERROR("ModBusTimer -- Id: %d -- Callback pointer is NULL! Skipped handle callback!", static_cast<int>(m_timerId));
}
