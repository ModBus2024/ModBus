#include<ModBus.h>

// Framework include
#include<Core/ModBusWin64Application.h>
#include<Core/ModBusWin64Screen.h>
#include<Factory/ModBusCreator.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>

// Monitor include
#include<Timer/ModBusTimer.h>

// Common include
#include<Common/ModBusEnumDeclare.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/SharedData.h>

#ifdef _QML
// UI include
#include<ModBusUILoader.h>
#include<ModBusUIFormatHelper.h>
#endif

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

#ifndef _QML
    // Create + Init MainWindow through QWidget
    m_mainWindow = new ModBusMainWindow(nullptr, "main-window");
    std::string sCSSPath = "";
    (void)ModBusResource::getInstance()->getStylePath(m_mainWindow->getId(), m_mainWindow->getType(), sCSSPath);
    if (!m_mainWindow->onInitialize(sCSSPath))
    {
        MODBUSLOG_ERROR ("Failed to init main window!");
        return false;
    }
#else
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

#endif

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
//    MODBUSLOG_INFO("Updating UI...");
#ifndef _QML
    m_mainWindow->onUpdate();
#else
    // Update UI (QtQuick)
#endif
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
    ModBusTimer::getInstance()->m_timer.start(MODBUS_MAIN_DELAYTIME);
#ifndef _QML
    m_mainWindow->onShow();
#endif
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

    QString sErrorMsg = "Cannot create type in QML. Not allowed";
    qmlRegisterUncreatableType<ModBusUIFormatHelper>("ModBus.FormatHelper", 1, 0, "ModBusUIFormatHelper", sErrorMsg);

    /*
     * Register C++ class to be used in QML
    */
    ModBusUIFormatHelper* pFormatHelper = dynamic_cast<ModBusUIFormatHelper*>(ModBusUILoader::getInstance()->getHelper(ecHelperType::Format));
    m_pContext->setContextProperty("FormatHelper", pFormatHelper);
}
