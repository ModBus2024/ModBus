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
        // Config Timer
        this->onInitTimer();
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
    this->onCleanTimer();
}

std::pair<bool, std::string> ModBusTimer::onInitTimer()
{
    MODBUSLOG_INFO("Init Timer -- Id: %d", static_cast<int>(m_timerId));
    bool bRtn = true;
    std::string msg = "Init ModBusTimer Successed!";

    // Set timer interval
    this->setInterval_milisec(m_interval);
    // Binding CallBack with QTimer::timeout signal
    QObject::connect(m_pInternalTimer, &QTimer::timeout, this, &ModBusTimer::onTimeout);

    // Init State
    for (int i = ecTimerState::NONE + 1; i < ecTimerState::MAX; i++)
    {
        TimerState* pState = STATE_MAP[i].second(i, STATE_MAP[i].first, this);
        if (pState)
        {
            MODBUSLOG_INFO("Create Success State: %s", pState->getStateName().c_str());
            m_timerStates[i] = pState;
        }
        else
        {
            bRtn = false;
            msg = "Failed to create TimerState: " + STATE_MAP[i].first;
            break;
        }
    }

    return [bRtn, msg];
}

void ModBusTimer::onCleanTimer()
{
    MODBUSLOG_INFO("Cleanning ModBusTimer - Id: %d - Free internal timer", static_cast<int>(m_timerId));
    // Free internal timer memory
    MOD_FREE_MEMORY(m_pInternalTimer)

    // Free State Array
    delete [] m_timerStates;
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

void ModBusTimer::TimerState_Started::start()
{
    MODBUSLOG_INFO("Timer Id: %d - already running! Skipped!!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Started::stop()
{
    MODBUSLOG_INFO("Stop Timer Id: %d!", static_cast<int>(m_pParent->getTimerId()));
    // Set stop flag to true
    m_pParent->m_bIsStopped = true;
    if (m_pParent->m_pInternalTimer)
    {
        // Stop Internal Timer
        m_pParent->m_pInternalTimer->stop();
        //  Request ModBusTimer change state to STOPPED
        m_pParent->changeState(ecTimerState::STOPPED);
    }
    else MODBUSLOG_ERROR("Failed to Stop Timer! Internal Timer pointer is NULL!");
}

void ModBusTimer::TimerState_Started::pause()
{
    MODBUSLOG_INFO("Pause Timer Id: %d!", static_cast<int>(m_pParent->getTimerId()));
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Pause Timer! Internal Timer pointer is NULL!");
        return;
    }

    // Get remaining interval before stop Internal Timer
    m_pParent->m_remainInterval = m_pParent->m_pInternalTimer->remainingTime();
    // Stop Internal Timer
    m_pParent->m_pInternalTimer->stop();
    // Request ModBusTimer change State to PAUSED
    m_pParent->changeState(ecTimerState::PAUSED);
}

void ModBusTimer::TimerState_Started::resume()
{
    MODBUSLOG_INFO("Timer Id: %d - already running! Skipped!!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Started::refresh(const int &_delay, const int &_timeout)
{
    MODBUSLOG_INFO("Refresh Timer Id: %d - Delay: %d - Duration: %d", static_cast<int>(m_pParent->getTimerId()), _delay, _timeout);
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Refresh Timer! Internal Timer pointer is NULL!");
        return;
    }

    // Stop Internal Timer
    m_pParent->m_pInternalTimer->stop();
    // Update duration value for internal timer
    m_pParent->setInterval_milisec(_timeout);
    // Update delay value for internal timer
    m_pParent->m_delay = _delay;
    // Request ModBusTimer change state to STOPPED
    m_pParent->changeState(ecTimerState::STOPPED);
}

void ModBusTimer::TimerState_Stopped::start()
{

}

void ModBusTimer::TimerState_Stopped::stop()
{

}

void ModBusTimer::TimerState_Stopped::pause()
{

}

void ModBusTimer::TimerState_Stopped::resume()
{

}

void ModBusTimer::TimerState_Stopped::refresh(const int &_delay, const int &_timeout)
{

}

void ModBusTimer::TimerState_Paused::start()
{

}

void ModBusTimer::TimerState_Paused::stop()
{

}

void ModBusTimer::TimerState_Paused::pause()
{

}

void ModBusTimer::TimerState_Paused::resume()
{

}

void ModBusTimer::TimerState_Paused::refresh(const int &_delay, const int &_timeout)
{

}

void ModBusTimer::start()
{
    MODBUSLOG_INFO("Starting Timer -- Id: %d -- Delay: %d -- Duration: %d", static_cast<int>(m_timerId), m_delay, m_interval);
    // After delay time, start internal Timer
    QTimer::singleShot(m_delay, m_pInternalTimer, &QTimer::start);
}
