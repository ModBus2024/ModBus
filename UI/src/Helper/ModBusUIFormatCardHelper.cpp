#include<Helper/ModBusUIFormatCardHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusDef.h>
#include<Common/SharedData.h>

ModBusUIFormatCardHelper::ModBusUIFormatCardHelper(QWidget* _target) :
	ModBusUIFormatHelper(_target),
	m_buttonInCardFormat(""),
	m_textWrapperFormat("")
{

}

bool ModBusUIFormatCardHelper::onInitialize(const std::string& _path)
{
	if (!ModBusUIFormatHelper::onInitialize(_path))
	{
		MODBUSLOG_ERROR("Failed to init Common format helper");
		return false;
	}

	if (!convertStyleToCardFormat(m_CardStyle))
	{
		MODBUSLOG_ERROR("Failed to convert CSS_Style to Card format");
		return false;
	}

	return true;
}

bool ModBusUIFormatCardHelper::applyCSSFormat(const stCardFormat& _cardFormat)
{
	std::string cssFormat = "";
	std::string background = _cardFormat.mBackground;
	COMOD_ALGORITHM_COMMON_REPLACESUBSTRING replaceSubStringPtr = ModBusSharedData::getInstance()->getReplaceSubString();
	replaceSubStringPtr(background, "linear-gradient", "qlineargradient");
	//replaceSubStringPtr(background, "linear-gradient", "qlineargradient");
	//replaceSubStringPtr(background, "linear-gradient", "qlineargradient");
	//replaceSubStringPtr(background, "linear-gradient", "qlineargradient");

	return true;
}

void ModBusUIFormatCardHelper::onFinalize()
{
	ModBusUIFormatHelper::onFinalize();

	if (!m_Buttons.empty())
	{
		m_Buttons.clear();
		std::list<std::string>().swap(m_Buttons);
	}

	if (!m_Texts.empty())
	{
		m_Texts.clear();
		std::list<std::string>().swap(m_Texts);
	}
}

void ModBusUIFormatCardHelper::onUpdate()
{
	// Nothing to do at this time!
}

std::list<std::string> ModBusUIFormatCardHelper::getButtons() const
{
	return m_Buttons;
}

std::string ModBusUIFormatCardHelper::getFrames() const
{
	return m_CardStyle;
}

std::list<std::string> ModBusUIFormatCardHelper::getTexts() const
{
	return m_Texts;
}

void ModBusUIFormatCardHelper::updateComponentList(const std::string& _header)
{
	MODBUSLOG_DEBUG("Parsing format for Card_*** component!");

	if (_header.find(".button-") != std::string::npos)
	{
		m_Buttons.emplace_back(m_cssMap[_header]);
	}
	else if (_header.find(".text-wrapper") != std::string::npos)
	{
		m_Texts.emplace_back(m_cssMap[_header]);
	}
	else if (_header.find(".buttons-") != std::string::npos)
	{
		m_buttonInCardFormat = m_cssMap[_header];
	}
	else if (_header.find(".card-") != std::string::npos)
	{
		m_CardStyle = m_cssMap[_header];
	}

	MODBUSLOG_DEBUG("Parsing format Done!");
}

bool ModBusUIFormatCardHelper::convertStyleToCardFormat(const std::string& _cssStyle)
{
	// Get spitString's function pointer
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFuncPtr = ModBusSharedData::getInstance()->getSplitStringPtr();

	if (!splitStringFuncPtr)
	{
		MODBUSLOG_ERROR("Failed to get splitString function pointer!");
		return false;
	}

	std::vector<std::string> parsedProperties = splitStringFuncPtr(_cssStyle, ';');

	for (auto& sProperty : parsedProperties)
	{
		std::vector<std::string> field = splitStringFuncPtr(sProperty, ':');
		addToCardFormat(field, m_cardFormat);
	}

	return true;
}

void ModBusUIFormatCardHelper::addToCardFormat(std::vector<std::string> _property, stCardFormat& _stCardFormat)
{
	if ("align-items" == _property.at(0))
	{
		_stCardFormat.mAlign_items = _property.at(1);
	}
	else if ("background" == _property.at(0))
	{
		_stCardFormat.mBackground = _property.at(1);
	}
	else if ("background-color" == _property.at(0))
	{
		_stCardFormat.mBackgroundColor = _property.at(1);
	}
	else if ("border" == _property.at(0))
	{
		_stCardFormat.mBorderRadius = _property.at(1);
	}
	else if ("border-color" == _property.at(0))
	{
		_stCardFormat.mBorderColor = _property.at(1);
	}
	else if ("flex-direction" == _property.at(0))
	{
		if ("column" == _property.at(1))
		{
			_stCardFormat.mLayoutDirection = Vertical;
		}
		else
		{
			_stCardFormat.mLayoutDirection = Horizontal;
		}
	}
	else if ("gap" == _property.at(0))
	{
		_stCardFormat.mLayoutInsidePadding = std::stoi(_property.at(1).substr(0, _property.at(1).find_first_not_of("0123456789")));
	}
	else if ("padding" == _property.at(0))
	{
		COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFuncPtr = ModBusSharedData::getInstance()->getSplitStringPtr();

		if (!splitStringFuncPtr)
		{
			MODBUSLOG_ERROR("Failed to get splitString function pointer!");
			return;
		}
		std::vector<std::string> outSidePaddingToken = splitStringFuncPtr(_property.at(1), ' ');

		int verticalPadding = std::stoi(outSidePaddingToken.at(0).substr(0, outSidePaddingToken.at(0).find_first_not_of("0123456789")));
		int horizontalPadding = std::stoi(outSidePaddingToken.at(1).substr(0, outSidePaddingToken.at(1).find_first_not_of("0123456789")));

		// Set value padding into OutSidePadding array
		_stCardFormat.mLayoutOutsidePadding[Top] = verticalPadding;
		_stCardFormat.mLayoutOutsidePadding[Bottom] = verticalPadding;
		_stCardFormat.mLayoutOutsidePadding[Left] = horizontalPadding;
		_stCardFormat.mLayoutOutsidePadding[Right] = horizontalPadding;
	}
}
