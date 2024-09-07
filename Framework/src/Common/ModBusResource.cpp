#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusDef.h>

ModBusResource* ModBusResource::m_pInstance = nullptr;

ModBusResource::ModBusResource() :
	m_Resource_Path(""),
	m_BG_Main_Path(""),
	m_CSS_Card_TCP_Path(""),
	m_Card_StyleSheet_Path(""),
	m_Style_Button_StyleSheet_Path(""),
	m_Normal_Button_StyleSheet_Path(""),
	m_Window_StyleSheet_Path("")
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

	m_Card_StyleSheet_Path = m_Resource_Path + "\\StyleSheet\\Card\\";
	m_Style_Button_StyleSheet_Path = m_Resource_Path + "\\StyleSheet\\Button\\Style_Button\\";
	m_Normal_Button_StyleSheet_Path = m_Resource_Path + "\\StyleSheet\\Button\\Normal_Button\\";
	m_Window_StyleSheet_Path = m_Resource_Path + "\\StyleSheet\\Window\\";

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

std::string ModBusResource::getStylePath(const std::string& _componentName, const ecComponentType& _componentType)
{
	std::string styleSheetPath = "";
	switch (_componentType)
	{
	case ecComponentType::Frame:
		styleSheetPath = m_Card_StyleSheet_Path + _componentName;
		break;
	case ecComponentType::Style_Button:
		styleSheetPath = m_Style_Button_StyleSheet_Path + _componentName;
		break;
	case ecComponentType::Normal_Button:
		MODBUSLOG_INFO("Normal Button style sheet is not supported yet!");
		break;
	case ecComponentType::Label:
		MODBUSLOG_INFO("Label style sheet is not supported yet!");
		break;
	case ecComponentType::TextField:
		MODBUSLOG_INFO("TextField style sheet is not supported yet!");
		break;
	default:
		MODBUSLOG_WARNING("Component type is None or invalid!");
		break;
	}

	return (styleSheetPath.compare("") == 0) ? styleSheetPath : styleSheetPath + ".css";
}
