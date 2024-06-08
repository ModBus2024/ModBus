#pragma once
#include<Core/pch.h>

namespace Main
{
	bool initialize(int _argc, char** _argv);
	int runModBusMain(int _argc, char** _argv);
	int runMainLoop(int _argc, char** _argv);
	void finalize(int _argc, char** _argv);
}