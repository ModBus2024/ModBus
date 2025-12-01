#pragma once
#include <Core/pch.h>
#include <Common/ModBusDef.h>
#include <Thread/ModBusThreadDefine.h>

// Include Qt Framework QTimer in ModBusTimer internally -> Prevent another service can create QTimer by itself
#include<QTimer>

/*
 * ModBusTimer
 * -----------
 * A Modbus-specific timer wrapper used within the Modbus application.
 *
 * Responsibilities:
 *  - Encapsulates a QTimer instance, exposing all standard QTimer functionality.
 *  - Adds Modbus-related extensions (e.g., protocol timeouts, inter-frame delays,
 *    retry scheduling, etc.).
 *  - Provides a higher-level API tailored for Modbus use cases while reusing
 *    Qt’s event-driven timer mechanism.
 *
 * Design notes:
 *  - Inherits from QObject to integrate with Qt’s signal/slot system.
 *  - Serves as the building block managed by ModBusTimerMonitor.
 */

#define MAX_RETRY 3

// Defined all callback types used in ModBusTimer
using TIMEOUT_FUNC = std::function<void()>;
using CLEAN_CALL_BACK = std::function<void(const int32_t&)>;

class MOD_API ModBusTimer : public QTimer
{
    Q_OBJECT
public:
    /*
     * This is ModBusTime constructor
     * [Exception] ModBusTimer will throw std::bad_alloc after 3 times failure when allocate (Dynamically) internal timer
     * [Exception] ModBusTimer will throw std::string if ModBusTimer init failed (ModBusTimer::onInitTimer return error)
     * -------------------------------------------------------------------------------------------------------------------------------------------
     * @param[in] <const ecModBusTimerId&> _timerId: ModBusTimer Id (Unique) for each ModBusTimer existed in ModBus Project
     * @param[in] <const TIMEOUT_FUNC&> _pCallBack: CallBack function that will be executed after signal QTimer::timeout be fired (Internal Timer)
     * @param[in] <const int&> _delay: ModBusTimer will auto start after _delay time (Default is 0) (Miliseconds)
     * @param[in] <const int&> _timeout: ModBusTimer timeout value (Default is 0) (Miliseconds)
    */
    ModBusTimer(const int32_t& _timerId, const TIMEOUT_FUNC& _pCallBack, const int& _delay=0, const int& _timeout=0);
    virtual ~ModBusTimer();

    MOD_FORCE_INLINE int32_t getTimerId() const;
    MOD_FORCE_INLINE void setInterval_milisec(const int&);
    MOD_FORCE_INLINE void setInterval_sec(const double&);
    MOD_FORCE_INLINE int interval_milisec() const;
    MOD_FORCE_INLINE double interval_sec() const;
    MOD_FORCE_INLINE bool isRunning() const;
    MOD_FORCE_INLINE ecModBusThreadId getOwnerThreadId() const;     // Get Thread Owner Id (Where this ModBusTimer lived in)
    void setOwnerThreadId(const ecModBusThreadId&);                 // Set Thread Owner Id (Where this ModBusTimer lived in)
    void setCallBack(const TIMEOUT_FUNC&);                          // Set CallBack function
    void setCleanCallBack(const CLEAN_CALL_BACK&);                  // Set Clean CallBack function

    virtual void startTimer();                                      // Start Internal Timer with configured interval
    virtual void stopTimer();                                       // Stop ModBusTimer -> Internal Timer will start with the begining of interval
    virtual void pauseTimer();                                      // Pause ModBusTimer
    virtual void resumeTimer();                                     // Resume ModBusTimer (Internal Timer will start with remaining interval before paused)
    virtual void refreshTimer(const int&, const int&);              // Refresh ModBusTimer with new delay/interval value (ModBusTimer will enter STOPPED state after refresh)
    virtual void restartTimer(const int&, const int&);              // Restart ModBusTimer with new delay/interval value (ModBusTimer will enter STARTED state after restart)
    // Get current StateId: Return pair of current: StateId & StateName
    MOD_FORCE_INLINE std::pair<int, std::string> getCurrentState() const;

    /*
     * ModBusTimer::singleShot schedules a one-time callable to run after a delay by
     * delegating to QTimer::singleShot. Being a **static** utility, it holds no
     * state and does not require a Timer instance.
     *
     * @param[in] _delayMs   Delay in milliseconds before invoking the callable.
     * @param[in] _callable  Function/lambda to invoke once the delay elapses
     *                       (alias: TIMEOUT_FUNC, expected signature: void()).
     * @param[in] _threadId  Target thread affinity. If omitted or set to
     *                       ecModBusThreadId::MAX, the callable runs on the
     *                       **calling thread’s** event loop. Otherwise, it is
     *                       delivered on the event loop of the specified Modbus
     *                       thread.
     *
     * @details
     *  - This method wraps the lambda/func overload of QTimer::singleShot and, when a
     *    target thread is specified, ensures the callback runs **in that thread’s
     *    event loop**. A lightweight context QObject is (or should be) created/
     *    reused and affinity-bound to the target QThread; the singleShot is then
     *    posted with that context so Qt invokes the callable on the correct thread.
     *  - If @_threadId == ecModBusThreadId::MAX (default), the call maps directly to
     *    `QTimer::singleShot(_delayMs, _callable)`; i.e., the callback executes on
     *    the **current** thread, provided it has a running event loop.
     *  - No persistent timer object is kept; Qt manages a transient, single-shot
     *    timer internally and frees it after firing.
     *
     * @note
     *  - Requires the **target thread** to have a running event loop at the time
     *    the shot is due; otherwise execution is delayed until the loop spins.
     *  - The callable should be **non-throwing**; exceptions cannot be propagated
     *    across thread boundaries. Handle errors inside `_callable`.
     *  - Be mindful of captures in `_callable`: avoid capturing objects that may be
     *    destroyed before the shot fires (use QPointer/weak_ptr or value captures).
     *  - Thread-safe to call; the function arranges delivery on the designated
     *    thread without exposing raw timer instances.
     *
     * @see QTimer::singleShot(), ModBusThreadMonitor (for obtaining target QThread)
    */
    static void singleShot(const uint32_t&, const TIMEOUT_FUNC&, const ecModBusThreadId& _threadId = ecModBusThreadId::MAX);

    /*--------------------------------------- BEGIN STATE REGION ---------------------------------------*/
protected:
#pragma region TimerState
    /*
     * State Machine mechanism for ModBusTimer -> There are 3 States in total
     * This is an inner class of ModBusTimer
     * @State[STOPPED] Default state. In this state, timer will not running. If ModBusTimer restart from this state -> Internal Timer will be started after m_delay ammount
     * @State[STARTED] Timer is running in this state
     * @State[PAUSED] Timer is paused (temporary stop). Internal timer will start from remaining interval (Before paused) till timer expried
    */
    enum class ecTimerState
    {
        NONE = -1,
        STOPPED,
        STARTED,
        PAUSED,
        MAX
    };

    // Define State Map macro
    class TimerState;
    class TimerState_Started;
    class TimerState_Stopped;
    class TimerState_Paused;
    using MODBUS_TIMER_STATE_MAP = std::unordered_map<ecTimerState, std::pair<std::string,std::function<TimerState*(const ecTimerState&, ModBusTimer*)>>>;

    MODBUS_TIMER_STATE_MAP STATE_MAP =
        {
            {ecTimerState::STOPPED, {"TIMERSTATE_STOPPED", std::bind([this](const ecTimerState& _id, ModBusTimer* _parent) {return new(std::nothrow) TimerState_Stopped(_id, _parent);}, std::placeholders::_1, std::placeholders::_2)}},
            {ecTimerState::STARTED, {"TIMERSTATE_STARTED", std::bind([this](const ecTimerState& _id, ModBusTimer* _parent) {return new(std::nothrow) TimerState_Started(_id, _parent);}, std::placeholders::_1, std::placeholders::_2)}},
            {ecTimerState::PAUSED, {"TIMERSTATE_PAUSED", std::bind([this](const ecTimerState& _id, ModBusTimer* _parent) {return new(std::nothrow) TimerState_Paused(_id, _parent);}, std::placeholders::_1, std::placeholders::_2)}}
        };

    class TimerState
    {
    public:
        /*
         * TimerState is interface of all State available in ModBusTimer, include: STARTED, STOPPED, PAUSED
         * @param[in] _stateId (const ecTimerState&): Timer State Id -> Default is ecTimerState::NONE
         * @param[in] _pParent (ModBusTimer*): Parent instance (ModBusTimer in this case)
         * TimerState has 6 pure virtual methods that is specified action for each State, include:
         *      + start <void>
         *      + stop <void>
         *      + pause <void>
         *      + resume <void>
         *      + refresh <void>
         * TimerState will triggered runtimer assert when NULL _pParent is passed
        */
        TimerState(const ecTimerState& _stateId=ecTimerState::NONE, ModBusTimer* _pParent=nullptr) :
            m_stateId(_stateId),
            m_pParent(_pParent)
        {
            // Trigger runtime assert when m_pParent is NULL
            MOD_ASSERT(m_pParent && "NULL Parent pointer passed into TimerState!!!! Abort!!");
            m_stateName = m_pParent->STATE_MAP[m_stateId].first;
        }
        virtual ~TimerState() = default;

        MOD_FORCE_INLINE std::string getStateName() const;
        MOD_FORCE_INLINE ecTimerState getStateId() const;

        virtual void init() = 0;
        virtual void start() = 0;                                               // Start Internal Timer with configured interval
        virtual void stop() = 0;                                                // Stop ModBusTimer -> Internal Timer will start with the begining of interval
        virtual void pause() = 0;                                               // Pause ModBusTimer
        virtual void resume() = 0;                                              // Resume ModBusTimer (Internal Timer will start with remaining interval before paused)
        virtual void refresh(const int& _delay=0, const int& _timeout=0) = 0;   // Refresh ModBusTimer with new delay/interval value

    protected:
        ModBusTimer* m_pParent;
        ecTimerState m_stateId;
        std::string m_stateName;
    };

    // STATRTED STATE
    class TimerState_Started : public TimerState
    {
    public:
        TimerState_Started(const ecTimerState& _stateId=ecTimerState::NONE, ModBusTimer* _pParent=nullptr) : TimerState(_stateId, _pParent) {}
        virtual ~TimerState_Started() = default;
        virtual void init() override;
        virtual void start() override;
        virtual void stop() override;
        virtual void pause() override;
        virtual void resume() override;
        virtual void refresh(const int& _delay=0, const int& _timeout=0) override;
    };

    // STOPPED STATE
    class TimerState_Stopped : public TimerState
    {
    public:
        TimerState_Stopped(const ecTimerState& _stateId=ecTimerState::NONE, ModBusTimer* _pParent=nullptr) : TimerState(_stateId, _pParent) {}
        virtual ~TimerState_Stopped() = default;
        virtual void init() override;
        virtual void start() override;
        virtual void stop() override;
        virtual void pause() override;
        virtual void resume() override;
        virtual void refresh(const int& _delay=0, const int& _timeout=0) override;
    };

    // PAUSED STATE
    class TimerState_Paused : public TimerState
    {
    public:
        TimerState_Paused(const ecTimerState& _stateId=ecTimerState::NONE, ModBusTimer* _pParent=nullptr) : TimerState(_stateId, _pParent) {}
        virtual ~TimerState_Paused() = default;
        virtual void init() override;
        virtual void start() override;
        virtual void stop() override;
        virtual void pause() override;
        virtual void resume() override;
        virtual void refresh(const int& _delay=0, const int& _timeout=0) override;
    };

    MOD_FORCE_INLINE void changeState(const ecTimerState&);
#pragma endregion // TimerState

    /*--------------------------------------- END STATE REGION ---------------------------------------*/

protected:
    /*
     * This method init values for internal timer and ModBusTimer (Called once insise constructor)
     * @pram[in] N/A
     * @param[out] <bool> result of onInit process
     * @param[out] <std::string> Info/Warning/Error message during init process
    */
    virtual MOD_FORCE_INLINE std::pair<bool, std::string> onInitTimer();
    virtual MOD_FORCE_INLINE void onCleanTimer();
    /*
     * ModBusTimer::onTimeout be mapped with QTimer::timeout signal through QObject::connect (Signal-Slot mechanism)
     * Used as wrapper of Main CallBack (m_pCallBack) -> Each time Internal timer expired, this method will be called first -> main call back
    */
    virtual void onTimeout();
    /*
     * ModBusTimer::onStartDelayed call directly to internal timer start function after a Delay interval
     * @pram[in] <const int&> _delay: Delay interval until onTimeout first execution (milisecond)
     * Execute when Signal ModBusTimer::triggerStartDelayed fired
    */
    virtual void onStartDelayed(const int&);

protected:
    /*
     * TIMEOUT_FUNC m_pCallBack function handle main ModBusApp logic when specified ModBusTimer expired
     * m_pCallBack only be executed in ModBusTimer::onTimeout()
     * TIMEOUT_FUNC is a Function Pointer macro that pointed to any function with type: std::function<void()>;
    */
    TIMEOUT_FUNC m_pCallBack{nullptr};

    /*
    * m_pCleanCallBack
    * ----------------
    * Deferred cleanup hook invoked once the timer is **actually destroyed**.
    *
    * Type: CLEAN_CALL_BACK  (i.e., a callable with signature `void(const int32_t&)`)
    *
    * Purpose:
    *  - Lets ModBusTimer notify ModBusTimerMonitor (or another owner) to purge bookkeeping
    *    *after* the timer truly dies (e.g., after a `deleteLater()`’s DeferredDelete is processed).
    *  - Typical actions: remove id->timer mappings, recycle the timer id into a reuse pool,
    *    disconnect signals, release resources associated with this timer.
    *
    * Invocation timing & thread-affinity:
    *  - Called from the timer’s destruction path (e.g., in `~ModBusTimer()` or a `destroyed(QObject*)`
    *    handler bound to the timer), which runs on the timer’s affinity thread.
    *  - By the time this callback executes, the ModBusTimer instance is in teardown;
    *    **do not dereference `this` inside the callback**.
    *
    * Contracts:
    *  - Optional and null-safe: if `m_pCleanCallBack == nullptr`, no cleanup is invoked.
    *  - Must be **fast**, **non-throwing**, and **idempotent** (safe if triggered exactly once).
    *  - Must **not** attempt to delete the timer (it is already being destroyed).
    *  - Prefer capturing only what is needed (e.g., `timerId`) by value and *never* capture `this`.
    *
    * Ownership & lifecycle:
    *  - Typically assigned by ModBusTimerMonitor at registration time.
    *  - Cleared automatically when the object is destroyed along with other members.
    */
    CLEAN_CALL_BACK m_pCleanCallBack{ nullptr };

    // Internal timer (Qt Framework: QTimer)
    int32_t m_timerId;
    int m_interval;                     // InternalTimer's timeout interval value (milisecond)
    int m_delay;                        // ModbusTimer's delay starting time (milisecond) (After this time, internal timer will be started)
    int m_remainInterval;               // Internal timer's remaining time till expired (milisecond)
    bool m_bIsPaused{false};
    bool m_bIsStopped{false};

    // States list
    TimerState* m_timerStates[static_cast<int>(ecTimerState::MAX)];
    ecTimerState m_currentStateId{ecTimerState::NONE};

    // Mutex protect ChangeState process
    std::mutex m_changeStateLock;

    // ThreadId that this time live in
    ecModBusThreadId m_ownerThreadId;
};
