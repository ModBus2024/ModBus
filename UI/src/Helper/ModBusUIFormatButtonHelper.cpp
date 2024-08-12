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

	// Init struct stComponentFormat m_format from m_mainStyle
	if (!convertStyleToButtonFormat(m_mainStyle))
	{
		MODBUSLOG_ERROR("Failed to convert CSS_Style to button format");
		return false;
	}

	// Convert value of atrribute in m_format to match with Qt-Language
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
	return m_format;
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
		m_format.mAlign_items = _property.at(1);
	}
	else if ("background" == _property.at(0))
	{
		m_format.mBackground = _property.at(1);
	}
	else if ("background-color" == _property.at(0))
	{
		m_format.mBackgroundColor = _property.at(1);
	}
	else if ("border-radius" == _property.at(0))
	{
		m_format.mBorderRadius = _property.at(1);
	}
	else if ("border-color" == _property.at(0))
	{
		m_format.mBorderColor = _property.at(1);
	}
	else if ("border" == _property.at(0))
	{
		m_format.mBorderColorGradient = _property.at(1);
	}
	else if ("flex-direction" == _property.at(0))
	{
		if ("column" == _property.at(1))
		{
			m_format.mLayoutDirection = Vertical;
		}
		else if ("row" == _property.at(1))
		{
			m_format.mLayoutDirection = Horizontal;
		}
		else
		{
			m_format.mLayoutDirection = Horizontal;
			MODBUSLOG_WARNING("Unknown layout direction!");
		}
	}
	else if ("gap" == _property.at(0))
	{
		m_format.mGap = std::stod(_property.at(1).substr(0, _property.at(1).find_first_not_of("0123456789")));
	}
	else if ("padding" == _property.at(0))
	{
		std::vector<std::string> paddingArr = splitStringFunc(_property.at(1), ',');
		double* pivot = m_format.mContentMargin;
		for (auto padding : paddingArr)
		{
			*pivot = stringToNumberFunc(padding);
			pivot++;
		}
	}
	else if ("margin" == _property.at(0))
	{
		std::vector<std::string> paddingArr = splitStringFunc(_property.at(1), ',');
		double* pivot = m_format.mMargin;
		for (auto padding : paddingArr)
		{
			*pivot = stringToNumberFunc(padding);
			pivot++;
		}
	}
	else if ("url" == _property.at(0))
	{
		m_format.mBGUrl = _property.at(1);
	}
	else if ("stroke" == _property.at(0))
	{
		m_format.mStroke = _property.at(1);
	}
	else if ("stroke-width" == _property.at(0))
	{
		m_format.mStrokeWidth = _property.at(1);
	}
	else if ("width" == _property.at(0))
	{
		m_format.mWidth = stringToNumberFunc(_property.at(1));
	}
	else if ("height" == _property.at(0))
	{
		m_format.mHeight = stringToNumberFunc(_property.at(1));
	}
	else
	{
		MODBUSLOG_WARNING("Type: %s -- does not supported yet!", _property.at(1).c_str());
	}
}

void ModBusUIFormatButtonHelper::convertCSSToQtFormat()
{
	// Convert background property
	if (m_format.mBackground.find("linear-gradient") != std::string::npos)
	{
		std::vector<std::string> propertiesTok = splitStringFunc(m_format.mBackground, '\n');

		// Set new properties string
		std::string sGradientProperties = "";
		std::string sGradientAngle = "";
		std::string sGradientColor = "";
		std::string sBackgroundColor = "";

		if (m_format.mBackgroundColor.find("rgba") != std::string::npos)
		{
			sBackgroundColor = convertGradientColorToQStyle(m_format.mBackgroundColor);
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

		m_format.mBackground = "qlineargradient(" + sGradientProperties + ")";
		if (sBackgroundColor.compare("") == 0)
		{
			m_format.mBackground.append(";\n");
			m_format.mBackground.append("background-color: " + m_format.mBackgroundColor);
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
	std::string backgroundStr = "background: " + m_format.mBackground;
	std::string borderRadiusStr = "border-radius: " + m_format.mBorderRadius;
	std::string borderColorStr = "border: " + m_format.mBorderColorGradient + " " + m_format.mBorderColor;
	std::string strokeStr = "stroke: " + m_format.mStroke + ";\n" + "stroke-width: " + m_format.mStrokeWidth;

	return backgroundStr + ";\n " + borderRadiusStr + ";\n" + borderColorStr + ";\n" + strokeStr + ";";
}
