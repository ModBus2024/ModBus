#pragma once
#include<Core/ModBusApplication.h>

class ModBusWin64Application : public ModBusApplication
{
public:
	ModBusWin64Application(int _argc, char* _argv[]);
	virtual	~ModBusWin64Application();
};