#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>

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
	if ("" == _rootPath)
	{
		MODBUSLOG_ERROR("Root path is empty!");
		return false;
	}

	m_Resource_Path = _rootPath + "Resource";

	return true;
}

MOD_ERROR ModBusResource::getImagePath(const std::string& _componentName, const ecComponentType& _componentType, std::string* _stateArr)
{
	MOD_ERROR error = E_OK;
	std::string sCommonPath = "";

	if (ecComponentType::None != _componentType || ecComponentType::MAX != _componentType)
	{
		// Get path to StyleSheet folder
		std::string sImagePath = m_Resource_Path.append("\\") \
												.append("Image\\");

		// Get Widget type as string
		std::string sWidgetType = ModBusEnumDeclare::getInstance()->convertToComponentTypeString(_componentType);
		if (sWidgetType.compare("") != 0)
		{
			// If Widget is a lable then its path is the same as Image Widget
			sWidgetType = (sWidgetType.compare("Label") == 0) ? "Image" : sWidgetType;

			sCommonPath.append(sImagePath.c_str()).append(sWidgetType.c_str())\
					   .append("\\").append(_componentName.c_str())\
					   .append("\\");

			_stateArr[eState::DEFAULT] = sCommonPath.append(_componentName.c_str()).append("-default").append(PNG_EXTEND.c_str());

			// If Widget is a Button, need to add full state
			if (ecComponentType::Button == _componentType)
			{
				_stateArr[eState::HOVER] = sCommonPath.append(_componentName.c_str()).append("-hover").append(PNG_EXTEND.c_str());
				_stateArr[eState::PRESSED] = sCommonPath.append(_componentName.c_str()).append("-pressed").append(PNG_EXTEND.c_str());
				_stateArr[eState::LOADING] = sCommonPath.append(_componentName.c_str()).append("-loading").append(PNG_EXTEND.c_str());
				_stateArr[eState::DISABLE] = sCommonPath.append(_componentName.c_str()).append("-disable").append(PNG_EXTEND.c_str());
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
	std::string sStyleSheetPath = m_Resource_Path.append("\\") \
												 .append("StyleSheet\\");

	// Make full path to CSS file
	_path.append(sStyleSheetPath.c_str()) \
		.append(sWidgetType.c_str()) \
		.append("\\") \
		.append(_componentName.c_str()) \
		.append(".css");

	return E_OK;
}
