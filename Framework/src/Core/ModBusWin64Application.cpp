#include<ModBus.h>

// Framework include
#include<Core/ModBusWin64Application.h>
#include<Core/ModBusWin64Screen.h>
#include<Factory/ModBusCreator.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>

// Monitor include
#include<Monitor/ModBusTimerMonitor.h>

// Common include
#include<Common/ModBusEnumDeclare.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/SharedData.h>

#include<ModBusUILoader.h>
#include<ModBusUIFormatHelper.h>
#include<APIs/Component/Interface/ModBusComponentBase.h>
#include<APIs/Data/Interface/ModBusUIData.h>

ModBusWin64Application::ModBusWin64Application(int _argc, char** _argv) :
    ModBusApplication(_argc, _argv)
{
}

bool ModBusWin64Application::onInitialize()
{
    // Init everythings here ...
    if (!ModBusLogger::getInstance().initialize())
    {
        return false;
    }

    MODBUSLOG_INFO ("Running main application initialize");

    if (!ModBusEnumDeclare::getInstance()->onInitialize())
    {
        MODBUSLOG_ERROR ("Failed to init Enum declare!");
        return false;
    }

    if (!ModBusEventHandler::getInstance()->onInitialize())
    {
        MODBUSLOG_ERROR ("Failed to init event handler!");
        return false;
    }

    g_ModBusCreator->createScreen();

    if (g_pScreen)
    {
        if (!g_pScreen->onInitialize())
        {
            MODBUSLOG_ERROR ("Failed to init ModBus Screen!");
            return false;
        }
    }

    /*
     * Init platform
    */
    if (!this->onInitializePlatform())
    {
        MODBUSLOG_ERROR ("Failed to init Platform!");
        return false;
    }

    /*
     * Init UI Loader
    */
    ModBusUILoader* pUILoader = ModBusUILoader::getInstance()->getInstance();
    if (pUILoader)
    {
        if (!pUILoader->onInitialize())
        {
            MODBUSLOG_ERROR("Failed to init ModBusUILoader");
            return false;
        }
    }
    else
    {
        MODBUSLOG_ERROR("Failed to created ModBusUILoader Instance");
        return false;
    }

    // Create + Init Windows through QtQuick
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif \
    // Load QML files (Ex: ModBusMain.qml) through QML engine
    if (!this->onInitQQMLEngine())
    {
        MODBUSLOG_ERROR("Failed to init QQmlApplicationEngine");
        return false;
    }

    return true;
}

bool ModBusWin64Application::onInitializePlatform()
{
    if (!createService())
    {
        MODBUSLOG_ERROR ("Failed to create Service!");
        return false;
    }

    if (!initService())
    {
        MODBUSLOG_ERROR ("Failed to init Service!");
        return false;
    }
    return true;
}

void ModBusWin64Application::onFinalizePlatform()
{
    destroyService();
}

void ModBusWin64Application::onFinalize()
{
    MODBUSLOG_INFO(" onFinalize");
    ModBusEventHandler::getInstance()->onFinalize();
    this->onFinalizePlatform();
    MOD_FREE_MEMORY(m_pEngine)
}

void ModBusWin64Application::onUpdate()
{
    // Update Event Handler
    ModBusEventHandler::getInstance()->dispatchEvent();

    // Update screen
    g_pScreen->onUpdate();
}

void ModBusWin64Application::onRendering()
{
    // Rendering UI.
    // MODBUSLOG_INFO("Updating UI...");
    // Update UI (QtQuick)
}

void ModBusWin64Application::mainLoop()
{
    if (ModBusSharedData::getInstance()->getTerminateProgramStatus())
    {
        this->quit();
    }
    onUpdate();
    onRendering();
}

int ModBusWin64Application::runMainLoop()
{
    // Mapping CallBack
    auto callBack = std::bind(&ModBusApplication::mainLoop, this);
    // Create main Timer
    ModBusTimerMonitor::getInstance()->createTimer(static_cast<int32_t>(ecModBusTimerId::MODBUSTIMER_MAIN), 0, MODBUS_MAIN_DELAYTIME * 1000, callBack, ecModBusThreadId::MODBUSTHREAD_BACKEND);
    // Start main Timer
    ModBusTimerMonitor::getInstance()->startTimer(static_cast<int32_t>(ecModBusTimerId::MODBUSTIMER_MAIN));

    // Start main event loop (In Main Thread)
    return exec();
}

bool ModBusWin64Application::onInitQQMLEngine()
{
    MODBUSLOG_INFO("-- ModBusWin64Application -- onInitQQMLEngine");
    bool bRtn = true;
    m_pEngine = new QQmlApplicationEngine();
    if (m_pEngine)
    {
        // Get Root Context pointer
        m_pContext = m_pEngine->rootContext();

        // Created Url for QML Main File
        const QUrl url(QStringLiteral("qrc:/ModBusMain.qml"));

        // Register all context need to be available in QML side
        this->onRegisterContext();
        // Loaded Main QML file into QQMLEngine after QQMLEngine created object successfully
        QObject::connect(
            m_pEngine,
            &QQmlApplicationEngine::objectCreated,
            this,
            [url](QObject* obj, const QUrl& objUrl) {
                if (!obj && url == objUrl)
                {
                    QCoreApplication::exit(-1);
                }
            },
            Qt::QueuedConnection);

        // Load QML Main File
        m_pEngine->load(url);
    }
    else
    {
        MODBUSLOG_ERROR("Failed to allocated QQmlApplicationEngine");
        bRtn = false;
    }

    return bRtn;
}

void ModBusWin64Application::onRegisterContext()
{
    MODBUSLOG_INFO("-- ModBusWin64Application -- onRegisterContext");

    /*
     * Register new SingleTon qml type
    */
    qmlRegisterSingletonType(QUrl(QStringLiteral("qrc:/Style.qml")), "Style", 1, 0, "Style");
    qmlRegisterSingletonType(QUrl(QStringLiteral("qrc:/Common.qml")), "Common", 1, 0, "Common");

    QString sErrorMsg = "Cannot create type in QML. Not allowed";
    qmlRegisterUncreatableType<ModBusUIFormatHelper>("ModBus.FormatHelper", 1, 0, "ModBusUIFormatHelper", sErrorMsg);
    qmlRegisterType<ModBusComponentBase*>("ModBus.Models", 1, 0, "ModBusComponentBase");
    qmlRegisterType<ModBusUIData*>("ModBus.Models", 1, 0, "ModBusUIData");

    /*
     * Register C++ class to be used in QML
    */
    ModBusUIFormatHelper* pFormatHelper = dynamic_cast<ModBusUIFormatHelper*>(ModBusUILoader::getInstance()->getHelper(ecHelperType::Format));
    m_pContext->setContextProperty("FormatHelper", pFormatHelper);

    MODBUSLOG_INFO("-- ModBusWin64Application -- onRegisterContext Successfully!");
}
