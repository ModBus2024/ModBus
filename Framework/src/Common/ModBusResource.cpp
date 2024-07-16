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

	/* Set images path */
	setMainBGPath(m_Resource_Path + g_sPathToMainBG);

	/* Set CSS format path */
	setCSSCardTCPPath(m_Resource_Path + g_sPathToTCPCardFormat);
	setCSSMainWindowPath(m_Resource_Path + g_sPathToMainWindowFormat);
	setCSSMainWindowNextButtonPath(m_Resource_Path + g_sPathToMainWindowButtonNext);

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

std::string ModBusResource::getCSSMainWindowPath() const
{
	return m_CSS_Window_Main_path;
}

void ModBusResource::setCSSMainWindowPath(const std::string& _filepath)
{
	m_CSS_Window_Main_path = _filepath;
}

std::string ModBusResource::getCSSMainWindowNextButtonPath() const
{
	return m_CSS_Window_Main_Next_Button_Path;
}

void ModBusResource::setCSSMainWindowNextButtonPath(const std::string& _filePath)
{
	m_CSS_Window_Main_Next_Button_Path = _filePath;
}

std::string ModBusResource::getImagePath(const std::string& _sUrl)
{
	return m_Resource_Path + _sUrl;
}
