#pragma once
#include<Core/pch.h>
#include<Event/ModBusEventHandler.h>

class SystemControl
{
public:
	SystemControl();
	virtual ~SystemControl();

	virtual bool onInitialize();
	virtual void onFinalize();

public:
	void shutDown();
};