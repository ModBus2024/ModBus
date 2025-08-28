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

ecModBusTimerId ModBusTimer::getTimerId() const
{
    return m_timerId;
}

void ModBusTimer::setCallBack(const TIMEOUT_FUNC& _callBack)
{
    if (isRunning())
    {
        // Skipped set new callback if timer is running
        MODBUSLOG_WARNING("Timer Id: %d is running! Cannot set new callback!", static_cast<int>(m_timerId));
        return;
    }

    if (_callBack != m_pCallback)
    {
        // Set new call back
        m_pCallBack = _callBack;
    }
    else MODBUSLOG_WARNING("NULL CallBack was Passed! Skipped setCallBack!");
}

void ModBusTimer::setInterval_milisec(const int& _timeout)
{
    if (isRunning())
    {
        // Skipped set new interval if timer is running
        MODBUSLOG_WARNING("Timer Id: %d is running! Cannot set new interval!", static_cast<int>(m_timerId));
        return;
    }

    if (!m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Internal Timer is NULL! Skipped set Interval!");
        return;
    }

    MODBUSLOG_INFO("Set interval for ModBusTimer Id: %d -- Value: %d (milisec)", static_cast<int>(m_timerId), _timeout);
    m_pInternalTimer->setInterval(_timeout);
}

void ModBusTimer::setInterval_sec(const double& _timeout)
{
    if (isRunning())
    {
        // Skipped set new interval if timer is running
        MODBUSLOG_WARNING("Timer Id: %d is running! Cannot set new interval!", static_cast<int>(m_timerId));
        return;
    }

    if (!m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Internal Timer is NULL! Skipped set Interval!");
        return;
    }

    MODBUSLOG_INFO("Set interval for ModBusTimer Id: %d -- Value: %d (sec)", static_cast<int>(m_timerId), _timeout);
    // QTimer::setInterval default unit is milisecond -> So need to scale up to 1000 times with unit of second
    m_pInternalTimer->setInterval(_timeout * 1000);
}

int ModBusTimer::interval_milisec() const
{
    return m_interval;
}

double ModBusTimer::interval_sec() const
{
    // Default m_interval is milisecond -> Need divide for 1000 to get unit of second
    return m_interval / 1000;
}

bool ModBusTimer::isRunning() const
{
    // ModBusTimer is running if Not Stopping and Not Pausing
    return !(m_bIsStopped || m_bIsPaused);
}

void ModBusTimer::start()
{

}

void ModBusTimer::stop()
{

}

void ModBusTimer::pause()
{

}

void ModBusTimer::resume()
{

}

void ModBusTimer::refresh(const int& _delay, const int& _timeout)
{

}

void ModBusTimer::restart(const int& _delay, const int& _timeout)
{

}

std::pair<int, std::string> ModBusTimer::getCurrentState() const
{
    int currentState = 0;
    std::string stateName = "";
    if (m_currentStateId == ecTimerState::NONE || m_currentStateId == ecTimerState::MAX) stateName = "INVALID_STATE";

    MODBUSLOG_INFO("ModBusTimer Id: %d -- Current State Id: %d -- State: %s", static_cast<int>(m_timerId), static_cast<int>(m_currentStateId), stateName.c_str());

    return [currentState, stateName];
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

void ModBusTimer::onStartDelayed(const int& _delay)
{
    if (!m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Internal Timer is NULL! Skipped Start Timer Id: %d!", static_cast<int>(m_timerId));
    }
    if (!_delay)
    {
        // If Delay is 0
        this->onTimeout();
        m_pInternalTimer->start();
    }
    else
    {
        // If Delay is not 0
        QTimer::singleShot(_delay, m_pInternalTimer,
                           [this]()
                           {
                               // Execute onTimerOut first
                               this->onTimeout();
                               // Start Timer
                               m_pInternalTimer->start();
                           });
    }
}

void ModBusTimer::TimerState_Started::init()
{
    MODBUSLOG_INFO("Init TimerState Id: %d -- Name: %s", static_cast<int>(m_stateId), STATE_MAP[m_stateId].first.c_str());
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Init TimerState! Internal Timer pointer is NULL!");
        return;
    }

    m_pParent->m_bIsPaused = false;
    m_pParent->m_bIsStopped = false;
}

void ModBusTimer::TimerState_Started::start()
{
    MODBUSLOG_INFO("Timer Id: %d - already running! Skipped!!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Started::stop()
{
    MODBUSLOG_INFO("Stop Timer Id: %d!", static_cast<int>(m_pParent->getTimerId()));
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
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Pause Timer! Internal Timer pointer is NULL!");
        return;
    }

    // Get remaining interval before stop Internal Timer
    m_pParent->m_remainInterval = m_pParent->m_pInternalTimer->remainingTime();
    MODBUSLOG_INFO("Pause Timer Id: %d -- Remaining time till next timeout: %d", static_cast<int>(m_pParent->getTimerId()), m_pParent->m_remainInterval);
    // Stop Internal Timer
    m_pParent->m_pInternalTimer->stop();
    // Request ModBusTimer change State to PAUSED
    m_pParent->changeState(ecTimerState::PAUSED);
}

void ModBusTimer::TimerState_Started::resume()
{
    MODBUSLOG_INFO("Timer Id: %d - already running! Skipped Resume Timer!!", static_cast<int>(m_pParent->getTimerId()));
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

void ModBusTimer::TimerState_Stopped::init()
{
    MODBUSLOG_INFO("Init TimerState Id: %d -- Name: %s", static_cast<int>(m_stateId), STATE_MAP[m_stateId].first.c_str());
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Init TimerState! Internal Timer pointer is NULL!");
        return;
    }

    m_pParent->m_bIsPaused = false;
    m_pParent->m_bIsStopped = true;
}

void ModBusTimer::TimerState_Stopped::start()
{
    MODBUSLOG_INFO("Start Timer Id: %d - Delay: %d - Duration: %d", static_cast<int>(m_pParent->getTimerId()), m_pParent->m_delay, m_pParent->m_interval);
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Start Timer! Internal Timer pointer is NULL!");
        return;
    }

    // Start ModBusTimer's internal timer after m_delay interval
    m_pParent->onStartDelayed(m_pParent->m_delay);

    // Change ModBusTimerState to STARED
    m_pParent->changeState(ecTimerState::STARTED);
}

void ModBusTimer::TimerState_Stopped::stop()
{
    MODBUSLOG_INFO("Timer Id: %d is not running! Skipped Stop Timer!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Stopped::pause()
{
    MODBUSLOG_INFO("Timer Id: %d is not running! Skipped Pause Timer!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Stopped::resume()
{
    MODBUSLOG_INFO("Timer Id: %d is not in PAUSED State! Skipped Resume Timer!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Stopped::refresh(const int &_delay, const int &_timeout)
{
    MODBUSLOG_INFO("Refresh Timer Id: %d - Delay: %d - Duration: %d", static_cast<int>(m_pParent->getTimerId()), _delay, _timeout);
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Refresh Timer! Internal Timer pointer is NULL!");
        return;
    }

    // Update duration value for internal timer
    m_pParent->setInterval_milisec(_timeout);
    // Update delay value for internal timer
    m_pParent->m_delay = _delay;
}

void ModBusTimer::TimerState_Paused::init()
{
    MODBUSLOG_INFO("Init TimerState Id: %d -- Name: %s", static_cast<int>(m_stateId), STATE_MAP[m_stateId].first.c_str());
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Init TimerState! Internal Timer pointer is NULL!");
        return;
    }

    m_pParent->m_bIsPaused = true;
    m_pParent->m_bIsStopped = false;
}

void ModBusTimer::TimerState_Paused::start()
{
    MODBUSLOG_INFO("Timer Id: %d is in PAUSED State! Please call Resume instead!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Paused::stop()
{
    MODBUSLOG_INFO("Timer Id: %d is in PAUSED State! Skipped Stop Timer!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Paused::pause()
{
    MODBUSLOG_INFO("Timer Id: %d is in PAUSED State! Skipped Pause Timer!", static_cast<int>(m_pParent->getTimerId()));
}

void ModBusTimer::TimerState_Paused::resume()
{
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Pause Timer! Internal Timer pointer is NULL!");
        return;
    }

    // Get remaining interval before stop Internal Timer
    MODBUSLOG_INFO("Resume Timer Id: %d -- Remaining time till next timeout: %d", static_cast<int>(m_pParent->getTimerId()), m_pParent->m_remainInterval);
    // Start Internal Timer after remaining interval
    m_pParent->onStartDelayed(m_pParent->m_remainInterval);
    // Request ModBusTimer change State to STARTED
    m_pParent->changeState(ecTimerState::STARTED);
}

void ModBusTimer::TimerState_Paused::refresh(const int &_delay, const int &_timeout)
{
    MODBUSLOG_INFO("Refresh Timer Id: %d - Delay: %d - Duration: %d", static_cast<int>(m_pParent->getTimerId()), _delay, _timeout);
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Refresh Timer! Internal Timer pointer is NULL!");
        return;
    }

    // Update duration value for internal timer
    m_pParent->setInterval_milisec(_timeout);
    // Update delay value for internal timer
    m_pParent->m_delay = _delay;
    // Request ModBusTimer change State to STOPPED
    m_pParent->changeState(ecTimerState::STOPPED);
}
