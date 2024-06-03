#include<Factory/ModBusCreator.h>
#include<Core/ModBusMain.h>
#include<Core/ModBusApplication.h>
#include<Timer/ModBusTimer.h>

namespace Main
{
	bool initialize(int _argc, char** _argv)
	{
		createModBusCreator();
		if (!g_ModBusCreator)
		{
			qDebug() << "Create ModBusCreator failed!\n";
			return false;
		}

		ModBusApplication* g_ModBusApp = g_ModBusCreator->createApplication(_argc, _argv);
		QTimer& timer = ModBusTimer::getInstance()->m_timer;

		if (g_ModBusApp)
		{
			if (!g_ModBusApp->onInitialize())
			{
				qDebug() << "Application init failed!\n";
				return false;
			}

			QObject::connect(&timer, &QTimer::timeout, g_ModBusApp, &ModBusApplication::mainLoop);
		}
		else
		{
			qDebug() << "Get ModBusApplication failed!\n";
			return false;
		}

		return true;
	}

	int runModBusMain(int _argc, char** _argv)
	{
		if (!initialize(_argc, _argv))
		{
			qDebug() << "ModBusMain: Initialize failed!\n";
		}

		int nRtn = runMainLoop(_argc, _argv);

		if (nRtn == 0)
		{
			finalize();
		}
		else
		{
			qDebug() << "ModBusMain: Something is wrong in runMainLoop!\n";
		}

		return nRtn;
	}

	int runMainLoop(int _argc, char** _argv)
	{
		ModBusApplication* g_ModBusApp = g_ModBusCreator->createApplication(_argc, _argv);
		if (g_ModBusApp)
		{
			return g_ModBusApp->runMainLoop();
		}
		else
		{
			qDebug() << "ModBusMain: Get ModBusApplication failed!\n";
			return -1;
		}
	}

	void finalize()
	{
		qDebug() << "ModBusMain: Finalize function called!\n";
		g_ModBusCreator->destroyApplication();
		MOD_FREE_MEMORY(g_ModBusCreator);
	}
}