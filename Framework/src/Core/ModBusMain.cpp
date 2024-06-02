#include<Core/ModBusMain.h>
#include<Factory/ModBusCreator.h>

ModBusApplication* g_ModBusApp = nullptr;

namespace Main
{
	bool initialize()
	{
		return true;
	}

	int runModBusMain(int _argc, char* _argv[])
	{
		if (!initialize())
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

	int runMainLoop(int _argc, char* _argv[])
	{
		// Application->run()
		return 0;
	}

	void finalize()
	{
		qDebug() << "ModBusMain: Finalize function called!\n";
	}
}