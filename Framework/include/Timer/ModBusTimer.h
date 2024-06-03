#pragma once
#include<Core/pch.h>

class MOD_API ModBusTimer
{
public:
	virtual ~ModBusTimer() = default;
	static ModBusTimer* getInstance();
	QTimer m_timer;
protected:
	ModBusTimer() = default;
	static ModBusTimer* m_instance;	
};