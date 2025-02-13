#pragma once
#include<Core/ModBusApplication.h>

#ifndef _QML
#include<Windows/ModBusMainWindow.h>
#endif

class MOD_API ModBusWin64Application : public ModBusApplication
{
public:
	ModBusWin64Application(int _argc, char** _argv);
	virtual	~ModBusWin64Application() = default;

	virtual bool onInitialize()	override;
	virtual void onFinalize()	override;
	virtual void onUpdate()		override;
	virtual void onRendering()	override;
	virtual int runMainLoop()	override;

public slots:
	virtual void mainLoop()		override;

protected:
	virtual bool onInitializePlatform() override;
	virtual void onFinalizePlatform() override;

    /*
     * Functions initialize for QtQuick platform
    */
    virtual void onRegisterContext();
    virtual bool onInitQQMLEngine();

private:
#ifndef _QML
	ModBusWindowBase* m_mainWindow{ nullptr };
#else
	QQmlApplicationEngine* m_pEngine{ nullptr };
    QQmlContext* m_pContext {nullptr};
#endif
};
