#pragma once
#include <Core/pch.h>

/*
 * ModBusTimerMonitor manages all ModBusTimer that used in ModBus App. Implement followed singleton
 * ModBusTimerMonitor handles: Create/Destroy/Access/Start/Pause/Reset/... ModBusTimer
 * ModBusTimerMonitor is: A proxy (warpper) of all ModBusTimer (Which is private inside TimerMonitor)
*/
class ModBusTimerMonitor
{
public:
    virtual ~ModBusTimerMonitor() = default;
    static ModBusTimerMonitor* getInstance();

private:
    ModBusTimerMonitor() = default;
    static ModBusTimerMonitor* m_pInstance;
};
