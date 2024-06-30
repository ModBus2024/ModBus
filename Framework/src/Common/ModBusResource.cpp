#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>

ModBusResource* ModBusResource::m_pInstance = nullptr;

ModBusResource::ModBusResource() :
	m_Resource_Path(""),
	m_BG_Main_Path(""),
	m_CSS_Card_TCP_Path("")
{

}

ModBusResource* ModBusResource::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new ModBusResource();
	}

	return m_pInstance;
}

bool ModBusResource::onInitialize(const std::string& _rootPath)
{
	if ("" == _rootPath)
	{
		MODBUSLOG_ERROR("Root path is empty!");
		return false;
	}

	m_Resource_Path = _rootPath + "Resource";

	m_BG_Main_Path = m_Resource_Path + "\\Background\\MainWindow\\BG_MainWindow.png";
	m_CSS_Card_TCP_Path = m_Resource_Path + "\\StyleSheet\\Card\\Card_Main_TCP.css";

	return true;
}

std::string ModBusResource::getMainBGPath() const
{
	return m_BG_Main_Path;
}

void ModBusResource::setMainBGPath(const std::string& _filePath)
{
	m_BG_Main_Path = _filePath;
}

std::string ModBusResource::getCSSCardTCPPath() const
{
	return m_CSS_Card_TCP_Path;
}

void ModBusResource::setCSSCardTCPPath(const std::string& _filepath)
{
	m_CSS_Card_TCP_Path = _filepath;
}
