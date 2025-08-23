#pragma once
#include <Core/pch.h>

enum class ecModBusTimerId;
template <typename R, typename... Args>
using TIMEOUT_FUNC = std::function<R(Args...)>;

/*
* ModBusTimer is a ModBus Application's specified Timer.
* Each ModBusTimer contain a QTimer (That have all feature of QTimer) + Specified feature related to ModBus Application
*/
class MOD_API ModBusTimer
{
public:
    ModBusTimer(const int& _timerId, const TIMEOUT_FUNC& _pCallBack, const int& _delay=0, const int& _timeout=0);
    virtual ~ModBusTimer() = default;

    ecModBusTimerId getTimerId();
    void setInterval_milisec(const int&);
    void setInterval_sec(const int&);
    int interval_milisec();
    int interval_sec();

    virtual bool isRunning();                                           // Check if ModBusTimer is running or not
    virtual void start();                                               // Start ModBusTimer with configured interval
    virtual void stop();                                                // Stop ModBusTimer -> Timer will start with the begining of interval
    virtual void pause();                                               // Pause ModBusTimer -> Timer will start with remaining interval
    virtual void resume();                                              // Resume ModBusTimer (Timer restart with remaining interval before paused)
    virtual void refresh(const int& _delay=0, const int& _timeout=0);   // Refresh ModBusTimer with new delay/interval value

private:
    /*
     * TIMEOUT_FUNC is a Function Pointer that pointed to any function with type (Generic Programming): template <typename R, typename... Args> std::function<R(Args...)>;
     * m_pCallBack is callback that will be executed each time QTimer::timeout be fired
     * @param[in] Type Args...: A list of arguments base on specifed binded function
     * @param[out] Type R: This function return a various type include basic C++ type/void/User defined type.
    */
    TIMEOUT_FUNC m_pCallback{nullptr};

    // Internal timer (Qt Framework: QTimer)
    QTimer* m_pInternalTimer{nullptr};
    ecModBusTimerId m_timerId;
    int m_interval;
    int m_remainInterval;
    bool m_bIsPaused{false};
    bool m_bIsStopped{false};
};
