#pragma once
#include <Core/pch.h>

enum class ecModBusTimerId;
template <typename R, typename... Args>
using TIMEOUT_FUNC = std::function<R(Args...)>;
#define MAX_RETRY 3

/*
* ModBusTimer is a ModBus Application's specified Timer.
* Each ModBusTimer contain a QTimer (That have all feature of QTimer) + Specified feature related to ModBus Application
*/
class MOD_API ModBusTimer : public QObject
{
    Q_OBJECT
public:
    /*
     * This is ModBusTime constructor
     * [Exception] ModBusTimer will throw std::bad_alloc after 3 times failure when allocate (Dynamically) internal timer
     * @param[in] <const int&> _timerId: ModBusTimer Id (Unique) for each ModBusTimer existed in ModBus Project
     * @param[in] <const TIMEOUT_FUNC&> _pCallBack: CallBack function that will be executed after signal QTimer::timeout be fired (Internal Timer)
     * @param[in] <const int&> _delay: ModBusTimer will auto start after _delay time (Default is 0) (Miliseconds)
     * @param[in] <const int&> _timeout: ModBusTimer timeout value (Default is 0) (Miliseconds)
    */
    ModBusTimer(const int& _timerId, const TIMEOUT_FUNC& _pCallBack, const int& _delay=0, const int& _timeout=0);
    virtual ~ModBusTimer();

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

protected:
    virtual MOD_FORCE_INLINE void onConfigTimer();                      // Configure initialize values for internal timer and ModBusTimer (Called once insise constructor)

    /*
     * ModBusTimer::onTimeout be mapped with QTimer::timeout signal through QObject::connect (Signal-Slot mechanism)
     * Used as wrapper of Main CallBack (m_pCallBack) -> Each time Internal timer expired, this method will be called first -> main call back
    */
    virtual void onTimeout();

    /*
     * TIMEOUT_FUNC m_pCallBack function handle main ModBusApp logic when specified ModBusTimer expired
     * m_pCallBack only be executed in ModBusTimer::onTimeout()
     * TIMEOUT_FUNC is a Function Pointer macro that pointed to any function with type (Generic Programming): template <typename R, typename... Args> std::function<R(Args...)>;
     * @param[in] Type Args...: A list of arguments base on specifed binded function
     * @param[out] Type R: This function return a various type include basic C++ type/void/User defined type.
    */
    TIMEOUT_FUNC m_pCallback{nullptr};

protected:
    // Internal timer (Qt Framework: QTimer)
    QTimer* m_pInternalTimer{nullptr};
    ecModBusTimerId m_timerId;
    int m_interval;
    int m_delay;
    int m_remainInterval;
    bool m_bIsPaused{false};
    bool m_bIsStopped{false};
};
