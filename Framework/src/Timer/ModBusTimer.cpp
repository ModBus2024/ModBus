#include<Timer/ModBusTimer.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusDef.h>

// Include Qt Framework QTimer in ModBusTimer internally -> Prevent another service can create QTimer by itself
#include<QTimer>

ModBusTimer::ModBusTimer(const ecModBusTimerId &_timerId, const TIMEOUT_FUNC &_pCallBack, const int &_delay, const int &_timeout) :
    m_timerId(_timerId),
    m_pCallBack(_pCallBack),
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
        // Sleep for 500ms before retry to allocate internal timer again (In case failure)
        Sleep(500);
    }
    while(!m_pInternalTimer && (nRetryCount < MAX_RETRY));

    if (m_pInternalTimer && m_pCallBack)
    {
        // Config Timer
        auto [initStatus, initMsg] = this->onInitTimer();
        if (!initStatus)
        {
            MODBUSLOG_ERROR("Failed to Init ModBusTimer! Thrown Error Message: %s", initMsg.c_str());
            // Throw error message
            throw initMsg;
        }
    }
    else
    {
        MODBUSLOG_ERROR("Failed to allocate internal timer! Thrown Exception!");
        // Throw bad_alloc exception after 3 times failed to allocate internal timer
        throw std::bad_alloc();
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

    if (_callBack)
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
    TimerState* currentState = m_timerStates[static_cast<int>(m_currentStateId)];
    if (!currentState)
    {
        MODBUSLOG_ERROR("Current Timer State is NULL or Invalid!!");
        return;
    }

    // Call Current State's start method
    currentState->start();
}

void ModBusTimer::stop()
{
    TimerState* currentState = m_timerStates[static_cast<int>(m_currentStateId)];
    if (!currentState)
    {
        MODBUSLOG_ERROR("Current Timer State is NULL or Invalid!!");
        return;
    }

    // Call Current State's stop method
    currentState->stop();
}

void ModBusTimer::pause()
{
    TimerState* currentState = m_timerStates[static_cast<int>(m_currentStateId)];
    if (!currentState)
    {
        MODBUSLOG_ERROR("Current Timer State is NULL or Invalid!!");
        return;
    }

    // Call Current State's pause method
    currentState->pause();
}

void ModBusTimer::resume()
{
    TimerState* currentState = m_timerStates[static_cast<int>(m_currentStateId)];
    if (!currentState)
    {
        MODBUSLOG_ERROR("Current Timer State is NULL or Invalid!!");
        return;
    }

    // Call Current State's resume method
    currentState->resume();

}

void ModBusTimer::refresh(const int& _delay, const int& _timeout)
{
    TimerState* currentState = m_timerStates[static_cast<int>(m_currentStateId)];
    if (!currentState)
    {
        MODBUSLOG_ERROR("Current Timer State is NULL or Invalid!!");
        return;
    }

    // Call Current State's refresh method
    currentState->refresh(_delay, _timeout);
}

void ModBusTimer::restart(const int& _delay, const int& _timeout)
{
    TimerState* currentState = m_timerStates[static_cast<int>(m_currentStateId)];
    if (!currentState)
    {
        MODBUSLOG_ERROR("Current Timer State is NULL or Invalid!!");
        return;
    }

    // Refresh Internal Timer with new Delay & Duration value
    currentState->refresh(_delay, _timeout);

    // Start Internal Timer after refresh
    currentState->start();
}

std::pair<int, std::string> ModBusTimer::getCurrentState() const
{
    int currentState = 0;
    std::string stateName = "";
    if (m_currentStateId == ecTimerState::NONE || m_currentStateId == ecTimerState::MAX) stateName = "INVALID_STATE";

    MODBUSLOG_INFO("ModBusTimer Id: %d -- Current State Id: %d -- State: %s", static_cast<int>(m_timerId), static_cast<int>(m_currentStateId), stateName.c_str());

    return {currentState, stateName};
}

void ModBusTimer::changeState(const ecTimerState& _nextStateId)
{
    std::lock_guard<std::mutex> lock(m_changeStateLock);
    MODBUSLOG_INFO("Change Timer (Id: %d) State from %s to %s!", static_cast<int>(m_timerId), STATE_MAP[m_currentStateId].first.c_str(), STATE_MAP[_nextStateId].first.c_str());

    if ((_nextStateId == ecTimerState::NONE) || (_nextStateId == ecTimerState::MAX))
    {
        MODBUSLOG_ERROR("Failed to change Timer (Id: %d) State! Invalid next StateId!", static_cast<int>(m_timerId));
        return;
    }

    TimerState* nextState = m_timerStates[static_cast<int>(_nextStateId)];
    if (!nextState)
    {
        MODBUSLOG_ERROR("Failed to change Timer (Id: %d) State! Next State is NULL or Invalid!", static_cast<int>(m_timerId));
        return;
    }

    // Init new State
    nextState->init();
    // Update current state Id
    m_currentStateId = _nextStateId;
}

std::pair<bool, std::string> ModBusTimer::onInitTimer()
{
    MODBUSLOG_INFO("Init Timer -- Id: %d", static_cast<int>(m_timerId));
    bool bRtn = true;
    std::string msg = "Init ModBusTimer Successed!";

    // Binding CallBack with QTimer::timeout signal
    QObject::connect(m_pInternalTimer, &QTimer::timeout, this, &ModBusTimer::onTimeout);

    // Init State
    for (int i = static_cast<int>(ecTimerState::NONE) + 1; i < static_cast<int>(ecTimerState::MAX); i++)
    {
        TimerState* pState = STATE_MAP[static_cast<ecTimerState>(i)].second(static_cast<ecTimerState>(i), this);
        if (pState)
        {
            MODBUSLOG_INFO("Create Success State: %s", pState->getStateName().c_str());
            m_timerStates[i] = pState;
        }
        else
        {
            bRtn = false;
            msg = "Failed to create TimerState: " + STATE_MAP[static_cast<ecTimerState>(i)].first;
            break;
        }
    }

    // Set default stateId = STOPPED
    m_currentStateId = ecTimerState::STOPPED;

    // Change + Init default state
    changeState(m_currentStateId);

    return {bRtn, msg};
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
    if (m_timerId != ecModBusTimerId::MODBUSTIMER_MAIN) MODBUSLOG_INFO("ModBusTimer -- Id: %d EXPIRED!", static_cast<int>(m_timerId));
    if (m_pCallBack)
    {
        // Run timed out callback
        m_pCallBack();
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

std::string ModBusTimer::TimerState::getStateName() const
{
    return m_stateName;
}

ModBusTimer::ecTimerState ModBusTimer::TimerState::getStateId() const
{
    return m_stateId;
}

void ModBusTimer::TimerState_Started::init()
{
    MODBUSLOG_INFO("Init TimerState Id: %d -- Name: %s", static_cast<int>(m_stateId), m_pParent->STATE_MAP[m_stateId].first.c_str());
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Init TimerState! Internal Timer pointer is NULL!");
        return;
    }

    /*
     * Calculate delay interval base on previous state
     * If previous state is PAUSED -> Re-Start Timer after Remaining interval
     * If previous state is STOPPED -> Re-Start Timer after Delay interval
    */
    int delayInterval = (m_pParent->m_bIsPaused) ? m_pParent->m_remainInterval : m_pParent->m_delay;

    // Update State's attributes
    m_pParent->m_bIsPaused = false;
    m_pParent->m_bIsStopped = false;

    // Start Internal Timer after delay interval
    m_pParent->onStartDelayed(delayInterval);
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

    // Update remaining interval before stop Internal Timer
    m_pParent->m_remainInterval = m_pParent->m_pInternalTimer->remainingTime();
    MODBUSLOG_INFO("Pause Timer Id: %d -- Remaining time till next timeout: %d", static_cast<int>(m_pParent->getTimerId()), m_pParent->m_remainInterval);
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

    // Update duration interval
    m_pParent->m_interval = _timeout;
    // Update delay value for internal timer
    m_pParent->m_delay = _delay;
    // Request ModBusTimer change state to STOPPED
    m_pParent->changeState(ecTimerState::STOPPED);
}

void ModBusTimer::TimerState_Stopped::init()
{
    MODBUSLOG_INFO("Init TimerState Id: %d -- Name: %s", static_cast<int>(m_stateId), m_pParent->STATE_MAP[m_stateId].first.c_str());
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Init TimerState! Internal Timer pointer is NULL!");
        return;
    }

    if (!m_pParent->m_bIsPaused)
    {
        // Stop Internal Timer if previous state is STARTED
        m_pParent->m_pInternalTimer->stop();
    }

    // Update State's attribute
    m_pParent->m_bIsPaused = false;
    m_pParent->m_bIsStopped = true;

    // Update duration value for internal timer
    m_pParent->setInterval_milisec(m_pParent->m_interval);
}

void ModBusTimer::TimerState_Stopped::start()
{
    MODBUSLOG_INFO("Start Timer Id: %d - Delay: %d - Duration: %d", static_cast<int>(m_pParent->getTimerId()), m_pParent->m_delay, m_pParent->m_interval);
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Start Timer! Internal Timer pointer is NULL!");
        return;
    }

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
    MODBUSLOG_INFO("Init TimerState Id: %d -- Name: %s", static_cast<int>(m_stateId), m_pParent->STATE_MAP[m_stateId].first.c_str());
    if (!m_pParent->m_pInternalTimer)
    {
        MODBUSLOG_ERROR("Failed to Init TimerState! Internal Timer pointer is NULL!");
        return;
    }

    // Stop Internal Timer
    m_pParent->m_pInternalTimer->stop();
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
