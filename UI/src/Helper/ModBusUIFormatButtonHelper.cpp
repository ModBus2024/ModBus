#include<Helper/ModBusUIFormatButtonHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/SharedData.h>

ModBusUIFormatButtonHelper::ModBusUIFormatButtonHelper(QWidget* _target) :
	ModBusUIFormatHelper(_target)
{

}

bool ModBusUIFormatButtonHelper::onInitialize(const std::string& _path)
{
	/*
		This operation for:
		- Load file CSS
		- Init m_css from file CSS
		- Init all component list that exist in this button (include m_mainStyle)
	*/
	if (!ModBusUIFormatHelper::onInitialize(_path))
	{
		MODBUSLOG_ERROR("Failed to init Common format helper");
		return false;
	}

	// Init struct stComponentFormat m_buttonFormat from m_mainStyle
	if (!convertStyleToButtonFormat(m_mainStyle))
	{
		MODBUSLOG_ERROR("Failed to convert CSS_Style to button format");
		return false;
	}

	// Convert value of atrribute in m_buttonFormat to match with Qt-Language
	convertCSSToQtFormat();

	return true;
}

void ModBusUIFormatButtonHelper::applyCSSFormatToTarget()
{
	std::string styleSheet = getStyleSheet();
	m_target->setStyleSheet(QString(styleSheet.c_str()));
}

std::string ModBusUIFormatButtonHelper::getStyleSheet()
{
	return this->createQtStyleSheet();
}

void ModBusUIFormatButtonHelper::onFinalize()
{
	ModBusUIFormatHelper::onFinalize();
}

void ModBusUIFormatButtonHelper::onUpdate()
{
	// Nothing to do at this time!
}

stComponentFormat ModBusUIFormatButtonHelper::getMainFormat() const
{
	return m_buttonFormat;
}

void ModBusUIFormatButtonHelper::getMainComponentList()
{

}

bool ModBusUIFormatButtonHelper::convertStyleToButtonFormat(const std::string& _cssStyle)
{
	std::vector<std::string> parsedProperties = splitStringFunc(_cssStyle, ';');

	for (auto& sProperty : parsedProperties)
	{
		std::vector<std::string> field = splitStringFunc(sProperty, ':');
		setButtonFormat(field);
	}

	return true;
}

void ModBusUIFormatButtonHelper::setButtonFormat(std::vector<std::string> _property)
{
	if ("align-items" == _property.at(0))
	{
		m_buttonFormat.mAlign_items = _property.at(1);
	}
	else if ("background" == _property.at(0))
	{
		m_buttonFormat.mBackground = _property.at(1);
	}
	else if ("background-color" == _property.at(0))
	{
		m_buttonFormat.mBackgroundColor = _property.at(1);
	}
	else if ("border-radius" == _property.at(0))
	{
		m_buttonFormat.mBorderRadius = _property.at(1);
	}
	else if ("border-color" == _property.at(0))
	{
		m_buttonFormat.mBorderColor = _property.at(1);
	}
	else if ("border" == _property.at(0))
	{
		m_buttonFormat.mBorderColorGradient = _property.at(1);
	}
	else if ("flex-direction" == _property.at(0))
	{
		if ("column" == _property.at(1))
		{
			m_buttonFormat.mLayoutDirection = Vertical;
		}
		else if ("row" == _property.at(1))
		{
			m_buttonFormat.mLayoutDirection = Horizontal;
		}
		else
		{
			m_buttonFormat.mLayoutDirection = Horizontal;
			MODBUSLOG_WARNING("Unknown layout direction!");
		}
	}
	else if ("gap" == _property.at(0))
	{
		m_buttonFormat.mLayoutInsidePadding = std::stoi(_property.at(1).substr(0, _property.at(1).find_first_not_of("0123456789")));
	}
	else if ("padding" == _property.at(0))
	{
		std::vector<std::string> outSidePaddingToken = splitStringFunc(_property.at(1), ' ');

		double verticalPadding = std::stod(outSidePaddingToken.at(0).substr(0, outSidePaddingToken.at(0).find_first_not_of("0123456789.")));
		double horizontalPadding = std::stod(outSidePaddingToken.at(1).substr(0, outSidePaddingToken.at(1).find_first_not_of("0123456789.")));

		// Set value padding into OutSidePadding array
		m_buttonFormat.mLayoutOutsidePadding[Top] = verticalPadding;
		m_buttonFormat.mLayoutOutsidePadding[Bottom] = verticalPadding;
		m_buttonFormat.mLayoutOutsidePadding[Left] = horizontalPadding;
		m_buttonFormat.mLayoutOutsidePadding[Right] = horizontalPadding;
	}
	else if ("url" == _property.at(0))
	{
		m_buttonFormat.mBGUrl = _property.at(1);
	}
	else if ("stroke" == _property.at(0))
	{
		m_buttonFormat.mStroke = _property.at(1);
	}
	else if ("stroke-width" == _property.at(0))
	{
		m_buttonFormat.mStrokeWidth = _property.at(1);
	}
	else if ("width" == _property.at(0))
	{
		m_buttonFormat.mWidth = stringToNumberFunc(_property.at(1));
	}
	else if ("height" == _property.at(0))
	{
		m_buttonFormat.mHeight = stringToNumberFunc(_property.at(1));
	}
}

void ModBusUIFormatButtonHelper::convertCSSToQtFormat()
{
	// Convert background property
	if (m_buttonFormat.mBackground.find("linear-gradient") != std::string::npos)
	{
		std::vector<std::string> propertiesTok = splitStringFunc(m_buttonFormat.mBackground, '\n');

		// Set new properties string
		std::string sGradientProperties = "";
		std::string sGradientAngle = "";
		std::string sGradientColor = "";
		std::string sBackgroundColor = "";

		if (m_buttonFormat.mBackgroundColor.find("rgba") != std::string::npos)
		{
			sBackgroundColor = convertGradientColorToQStyle(m_buttonFormat.mBackgroundColor);
			sGradientColor.append(sBackgroundColor);
			sGradientColor.append(",\n");
		}

		for (std::string& prop : propertiesTok)
		{
			if (prop.find("deg") != std::string::npos)
			{
				sGradientAngle = "spread:pad,\n" + angleToCoordinateFunc(prop) + ",\n";
			}
			else if (prop.find("rgba") != std::string::npos)
			{
				sGradientColor.append(convertGradientColorToQStyle(prop));
				sGradientColor.append(",\n");
			}
		}

		// Remove the last ",\n" to "\n"  in GradientColor string
		int64_t  pos = sGradientColor.rfind(",\n");
		if (std::string::npos != pos)
		{
			sGradientColor.replace(pos, std::string(",\n").length(), "\n");
		}

		sGradientProperties = sGradientAngle + sGradientColor;

		m_buttonFormat.mBackground = "qlineargradient(" + sGradientProperties + ")";
		if (sBackgroundColor.compare("") == 0)
		{
			m_buttonFormat.mBackground.append(";\n");
			m_buttonFormat.mBackground.append("background-color: " + m_buttonFormat.mBackgroundColor);
		}
	}
}

std::string ModBusUIFormatButtonHelper::convertGradientColorToQStyle(const std::string& _cssStyle)
{
	std::stringstream qtStyle;
	std::vector<std::string> token;

	// Split rgba property at the last space symbol
	int splitPos = _cssStyle.rfind(' ');

	if (std::string::npos != splitPos && _cssStyle[(int64_t)splitPos - 1] == ')')
	{
		token.emplace_back(_cssStyle.substr(0, splitPos));
		token.emplace_back(_cssStyle.substr((int64_t)splitPos + 1));
		std::string percentStr = std::to_string(stringToNumberFunc(token.at(1)) / 100);
		qtStyle << "stop:" << percentStr << " " << token.at(0);
	}
	else
	{
		if (std::string::npos != splitPos)
		{
			qtStyle << "stop: 0 " << _cssStyle;
		}
		else
		{
			MODBUSLOG_ERROR("Cannot find space symbol in string!");
			return "";
		}
	}

	return qtStyle.str();
}

std::string ModBusUIFormatButtonHelper::createQtStyleSheet()
{
	std::string backgroundStr = "background: " + m_buttonFormat.mBackground;
	std::string borderRadiusStr = "border-radius: " + m_buttonFormat.mBorderRadius;
	std::string borderColorStr = "border: " + m_buttonFormat.mBorderColorGradient + " " + m_buttonFormat.mBorderColor;
	std::string strokeStr = "stroke: " + m_buttonFormat.mStroke + ";\n" + "stroke-width: " + m_buttonFormat.mStrokeWidth;

	return backgroundStr + ";\n " + borderRadiusStr + ";\n" + borderColorStr + ";\n" + strokeStr + ";";
}
