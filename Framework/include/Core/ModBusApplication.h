#pragma once
#include<Core/pch.h>

class MOD_API ModBusApplication : public QApplication
{
	Q_OBJECT
public:
	ModBusApplication(int _argc, char** _argv) : QApplication(_argc, _argv) {};
	virtual ~ModBusApplication() = default;

	virtual bool onInitialize()	= 0;
	virtual void onFinalize()	= 0;
	virtual void onUpdate()		= 0;
	virtual void onRendering()	= 0;
	virtual int runMainLoop()	= 0;

public:
	virtual void mainLoop()		= 0;

protected:
	virtual bool onInitializePlatform() = 0;
	virtual void onFinalizePlatform() = 0;
};