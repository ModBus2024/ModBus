#pragma once
#include<Core/ModBusApplication.h>

class ModBusWin64Application : public ModBusApplication
{
public:
	ModBusWin64Application(int _argc, char** _argv);
	virtual	~ModBusWin64Application() = default;

	virtual bool onInitialize()	override;
	virtual void onFinalize()	override;
	virtual void onUpdate()		override;
	virtual void onRendering()	override;
	virtual void mainLoop()		override;
	virtual int runMainLoop()	override;
};