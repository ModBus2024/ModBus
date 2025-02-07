#include<ModBusUILoader.h>
#include<Common/ModBusResource.h>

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

bool ModBusUILoader::onInitialize(const std::string &_path)
{

}
