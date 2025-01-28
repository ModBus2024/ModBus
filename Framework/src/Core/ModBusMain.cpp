#include<Factory/ModBusCreator.h>
#include<Core/ModBusMain.h>
#include<Core/ModBusApplication.h>
#include<Core/ModBusScreen.h>
#include<Timer/ModBusTimer.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>

namespace Main
{
	std::string getRootPath(char** _argv)
	{
		std::string sResult = "";
#ifndef _QML
		// If deploy using QtWidget: RootPath should be FullPath to resource file
		std::string origin(*_argv);
		std::string token = "";
		std::stringstream ss(origin);
		while (std::getline(ss, token, '\\'))
		{
			sResult += token + "\\";
			if ("ModBus" == token)
			{
				break;
			}
		}
#else
		// If deploy using QtQuick: RootPath should be qrc:/
		sResult = "qrc:/";
#endif

		return sResult;
	}

	bool initialize(int _argc, char** _argv)
	{
		createModBusCreator();
		if (!g_ModBusCreator)
		{
			MODBUSLOG_ERROR ("Create ModBusCreator failed!\n");
			return false;
		}

		ModBusApplication* pModBusApp = g_ModBusCreator->createApplication(_argc, _argv);
		QTimer& timer = ModBusTimer::getInstance()->m_timer;

		if (!ModBusResource::getInstance()->onInitialize(getRootPath(_argv)))
		{
			MODBUSLOG_ERROR ("Resource init failed!\n");
			return false;
		}

		if (pModBusApp)
		{
			if (!pModBusApp->onInitialize())
			{
				MODBUSLOG_ERROR ("Application init failed!\n");
				return false;
			}

			QObject::connect(&timer, &QTimer::timeout, pModBusApp, &ModBusApplication::mainLoop);
		}
		else
		{
			MODBUSLOG_ERROR ("Get ModBusApplication failed!\n");
			return false;
		}

		return true;
	}

	int runModBusMain(int _argc, char** _argv)
	{
		if (!initialize(_argc, _argv))
		{
			MODBUSLOG_ERROR ("ModBusMain: Initialize failed!\n");
			return EXIT_FAILURE;
		}

		int nRtn = runMainLoop(_argc, _argv);

		if (nRtn == 0)
		{
			finalize(_argc, _argv);
		}
		else
		{
			MODBUSLOG_ERROR ("ModBusMain: Something is wrong in runMainLoop! Exit Code: %d", nRtn);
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
			MODBUSLOG_ERROR ("ModBusMain: Get ModBusApplication failed!");
			return -1;
		}
	}

	void finalize(int _argc, char** _argv)
	{
		ModBusApplication* pModBusApp = g_ModBusCreator->createApplication(_argc, _argv);
		if (pModBusApp)
		{
			pModBusApp->onFinalize();
			g_ModBusCreator->destroyApplication();
		}

		if (g_pScreen)
		{
			g_pScreen->onFinalize();
			g_ModBusCreator->destroyScreen();
		}

		destroyModBusCreator();
	}
}