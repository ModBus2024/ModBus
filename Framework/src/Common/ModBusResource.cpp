#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>
#include<Common/SharedData.h>

ModBusResource* ModBusResource::m_pInstance = nullptr;

ModBusResource::ModBusResource() :
	m_Resource_Path("")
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
#ifndef _QML
    if ("" == _rootPath)
    {
        MODBUSLOG_ERROR("Root path is empty!");
        return false;
    }

	m_Resource_Path = _rootPath + "Resource";
#else
    m_Resource_Path = "qrc:/Resource";
#endif

	return true;
}

MOD_ERROR ModBusResource::getImagePath(const std::string& _componentName, const ecComponentType& _componentType, std::string* _stateArr)
{
	MOD_ERROR error = E_OK;
	std::string sCommonPath = "";

	if (ecComponentType::None != _componentType || ecComponentType::MAX != _componentType)
    {
		// Get Widget type as string
		std::string sWidgetType = ModBusEnumDeclare::getInstance()->convertToComponentTypeString(_componentType);
		if (sWidgetType.compare("") != 0)
		{
			// If Widget is a lable then its path is the same as Image Widget
            sWidgetType = (sWidgetType.compare("Label") == 0) ? "Image" : sWidgetType;

#ifndef _QML
            std::string sImagePath = m_Resource_Path + "\\" + "Image\\";
			sCommonPath.append(sImagePath.c_str()).append(sWidgetType.c_str())\
					   .append("\\").append(_componentName.c_str())\
                       .append("\\");

            COMOD_ALGORITHM_COMMON_REPLACESUBSTRING pReplaceStr = ModBusSharedData::getInstance()->getReplaceSubString();
            pReplaceStr(sCommonPath, "\\", "/");
#else
            std::string sImagePath = m_Resource_Path + "/" + "Image/";
            sCommonPath.append(sImagePath.c_str()).append(sWidgetType.c_str()).append("/");
#endif

			_stateArr[eState::DEFAULT] = sCommonPath + _componentName.c_str() + "-default" + PNG_EXTEND;

			// If Widget is a Button, need to add full state
			if (ecComponentType::Button == _componentType)
			{
				_stateArr[eState::HOVER] = sCommonPath + _componentName.c_str() + "-hover" + PNG_EXTEND;
				_stateArr[eState::PRESSED] = sCommonPath + _componentName.c_str() + "-pressed" + PNG_EXTEND;
				_stateArr[eState::LOADING] = sCommonPath + _componentName.c_str() + "-loading" + PNG_EXTEND;
				_stateArr[eState::DISABLE] = sCommonPath + _componentName.c_str() + "-disable" + PNG_EXTEND;
			}
		}
		else
		{
			MODBUSLOG_WARNING("WidgetType string is empty, invalid widget type!");
			error = E_ERROR;
		}
	}
	else
	{
		MODBUSLOG_WARNING("Widget's type is invalid!");
		error = E_ERROR;
	}

	return error;
}

MOD_ERROR ModBusResource::getStylePath(const std::string& _componentName, const ecComponentType& _componentType, std::string& _path)
{
	// Reset cssPath
	_path = "";

	// Get Widget type as string
	std::string sWidgetType = ModBusEnumDeclare::getInstance()->convertToComponentTypeString(_componentType);
	if (sWidgetType.compare("") == 0)
	{
		MODBUSLOG_WARNING("WidgetType string is empty, invalid widget type!");
		return E_ERROR;
	}

	// If Widget is a lable then its path is the same as Image Widget
	sWidgetType = (sWidgetType.compare("Label") == 0) ? "Image" : sWidgetType;

	// Get path to StyleSheet folder
	std::string sStyleSheetPath = m_Resource_Path + "\\" + "StyleSheet\\";

	// Make full path to CSS file
	_path.append(sStyleSheetPath.c_str()) \
		.append(sWidgetType.c_str()) \
		.append("\\") \
		.append(_componentName.c_str()) \
		.append(".css");

	return E_OK;
}
