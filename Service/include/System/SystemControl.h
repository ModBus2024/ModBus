#pragma once
#include<Core/pch.h>

class SystemControl
{
public:
	SystemControl() = default;
	virtual ~SystemControl() = default;

	virtual bool onInitialize();
	virtual void onFinalize();

public:
	void shutDown();
};