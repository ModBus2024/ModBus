#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>

ModBusResource* ModBusResource::m_pInstance = nullptr;

ModBusResource* ModBusResource::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new ModBusResource();
	}

	return m_pInstance;
}

bool ModBusResource::onInitialize(const std::string& _arg)
{
	m_Resource_Path = _arg + "Resource";
	if ("" == m_Resource_Path)
	{
		MODBUSLOG_ERROR("Failed to init resource path!");
	}

	m_BG_Main_Path = m_Resource_Path + "\\Background" + "\\MainWindow" + "\\BG_MainWindow.jfif";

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