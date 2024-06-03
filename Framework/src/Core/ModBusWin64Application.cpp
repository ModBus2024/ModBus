#include<Core/ModBusWin64Application.h>
#include<Timer/ModBusTimer.h>
#include<Common/ModBusDef.h>

ModBusWin64Application::ModBusWin64Application(int _argc, char** _argv) :
	ModBusApplication(_argc, _argv)
{

}

bool ModBusWin64Application::onInitialize()
{
	// Init everythings here ...
	qDebug() << "Running main application initialize";
	return true;
}

void ModBusWin64Application::onFinalize()
{
	qDebug() << "Free memories...";
}

void ModBusWin64Application::onUpdate()
{
	// All modules updates here.
	qDebug() << "Updating application plaform...";
}

void ModBusWin64Application::onRendering()
{
	// Rendering UI.
	qDebug() << "Updating UI...";
}

void ModBusWin64Application::mainLoop()
{
	onUpdate();
	onRendering();
}

int ModBusWin64Application::runMainLoop()
{
	ModBusTimer::getInstance()->m_timer.start(MODBUS_MAIN_DELAYTIME);
	return exec();
}