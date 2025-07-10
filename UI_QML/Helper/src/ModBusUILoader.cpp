#include<ModBusUILoader.h>

// Common include
#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>

// Helpers include
#include<ModBusUIFormatHelper.h>

ModBusUILoader* ModBusUILoader::m_pInstance = nullptr;

ModBusUILoader::ModBusUILoader(QObject *parent) :
    m_pFormatHelper(nullptr)
{

}

ModBusUILoader* ModBusUILoader::getInstance()
{
    if (!m_pInstance)
    {
        m_pInstance = new ModBusUILoader(nullptr);
    }

    return m_pInstance;
}

bool ModBusUILoader::onInitialize()
{
    if (!onHelperInit())
    {
        MODBUSLOG_ERROR("Failed to init Helpers!");
        return false;
    }

    return true;
}

void ModBusUILoader::onUpdate()
{
    // Updated properties or component's status
}

void ModBusUILoader::onFinalize()
{
    MODBUSLOG_INFO("ModBusUILoader -- onFinalize");

    // Clean Helpers's memories
    MOD_FREE_MEMORY(m_pFormatHelper)
}

bool ModBusUILoader::onHelperInit()
{
    // Init Format Hepler
    MODBUSLOG_INFO("ModBusUILoader -- onHelperInit Started...");

    m_pFormatHelper = new ModBusUIFormatHelper();
    if (m_pFormatHelper)
    {
        if (!m_pFormatHelper->onInitialize(":/Resource/Properties"))
        {
            MODBUSLOG_ERROR("Failed to init Format Heler!");
            return false;
        }
    }
    else
    {
        MODBUSLOG_ERROR("Failed to created Format Helper Instance");
        return false;
    }

    MODBUSLOG_INFO("ModBusUILoader -- onHelperInit Finished Successfully!");
    return true;
}

ModBusUIHelper* ModBusUILoader::getHelper(const ecHelperType& _helperType)
{
    MODBUSLOG_INFO("ModBusUILoader -- getHelper");
    MODBUSLOG_INFO("ModBusUILoader -- getHelper -- HelperType: %d", static_cast<int>(_helperType));
    ModBusUIHelper* pHelper = nullptr;
    switch (_helperType)
    {
    case ecHelperType::Format:
        pHelper = m_pFormatHelper;
        break;
    default:
        MODBUSLOG_WARNING("Helper type is not supported!");
        break;
    }

    MODBUSLOG_INFO("ModBusUILoader -- getHelper Successfully!");

    return pHelper;
}
