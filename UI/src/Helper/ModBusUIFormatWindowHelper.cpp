#include<Helper/ModBusUIFormatWindowHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/SharedData.h>

ModBusUIFormatWindowHelper::ModBusUIFormatWindowHelper(QWidget* _target) :
	ModBusUIFormatHelper(_target)
{

}

bool ModBusUIFormatWindowHelper::onInitialize(const std::string& _path)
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

	// Init struct stComponentFormat m_windowFormat from m_mainStyle
	if (!convertStyleToWindowFormat(m_mainStyle))
	{
		MODBUSLOG_ERROR("Failed to convert CSS_Style to button format");
		return false;
	}

	// Convert value of atrribute in m_windowFormat to match with Qt-Language
	convertCSSToQtFormat();

	return true;
}

void ModBusUIFormatWindowHelper::applyCSSFormatToTarget()
{
	std::string styleSheet = this->createQtStyleSheet();
	m_target->setStyleSheet(QString(styleSheet.c_str()));
}

std::string ModBusUIFormatWindowHelper::getStyleSheet()
{
	return this->createQtStyleSheet();
}

void ModBusUIFormatWindowHelper::onFinalize()
{
	ModBusUIFormatHelper::onFinalize();
}

void ModBusUIFormatWindowHelper::onUpdate()
{
	// Nothing to do at this time!
}

stComponentFormat ModBusUIFormatWindowHelper::getMainFormat() const
{
	return m_windowFormat;
}

bool ModBusUIFormatWindowHelper::convertStyleToWindowFormat(const std::string& _cssStyle)
{
	std::vector<std::string> parsedProperties = splitStringFunc(_cssStyle, ';');

	for (auto& sProperty : parsedProperties)
	{
		std::vector<std::string> field = splitStringFunc(sProperty, ':');
		setWindowFormat(field);
	}

	return true;
}

void ModBusUIFormatWindowHelper::setWindowFormat(std::vector<std::string> _property)
{
	if ("align-items" == _property.at(0))
	{
		m_windowFormat.mAlign_items = _property.at(1);
	}
	else if ("background" == _property.at(0))
	{
		m_windowFormat.mBackground = _property.at(1);
	}
	else if ("background-color" == _property.at(0))
	{
		m_windowFormat.mBackgroundColor = _property.at(1);
	}
	else if ("border-radius" == _property.at(0))
	{
		m_windowFormat.mBorderRadius = _property.at(1);
	}
	else if ("border-color" == _property.at(0))
	{
		m_windowFormat.mBorderColor = _property.at(1);
	}
	else if ("border" == _property.at(0))
	{
		m_windowFormat.mBorderColorGradient = _property.at(1);
	}
	else if ("flex-direction" == _property.at(0))
	{
		if ("column" == _property.at(1))
		{
			m_windowFormat.mLayoutDirection = Vertical;
		}
		else if ("row" == _property.at(1))
		{
			m_windowFormat.mLayoutDirection = Horizontal;
		}
		else
		{
			MODBUSLOG_WARNING("Unknown layout direction!");
		}
	}
	else if ("gap" == _property.at(0))
	{
		m_windowFormat.mLayoutInsidePadding = std::stoi(_property.at(1).substr(0, _property.at(1).find_first_not_of("0123456789")));
	}
	else if ("padding" == _property.at(0))
	{
		std::vector<std::string> outSidePaddingToken = splitStringFunc(_property.at(1), ' ');

		int verticalPadding = std::stoi(outSidePaddingToken.at(0).substr(0, outSidePaddingToken.at(0).find_first_not_of("0123456789")));
		int horizontalPadding = std::stoi(outSidePaddingToken.at(1).substr(0, outSidePaddingToken.at(1).find_first_not_of("0123456789")));

		// Set value padding into OutSidePadding array
		m_windowFormat.mLayoutOutsidePadding[Top] = verticalPadding;
		m_windowFormat.mLayoutOutsidePadding[Bottom] = verticalPadding;
		m_windowFormat.mLayoutOutsidePadding[Left] = horizontalPadding;
		m_windowFormat.mLayoutOutsidePadding[Right] = horizontalPadding;
	}
	else if ("background-size" == _property.at(0))
	{
		m_windowFormat.mBackgroundSize = _property.at(1);
	}
	else if ("background-position" == _property.at(0))
	{
		m_windowFormat.mBackgroundPosition = _property.at(1);
	}
}

void ModBusUIFormatWindowHelper::convertCSSToQtFormat()
{
	// Convert background property
	if (m_windowFormat.mBackground.find("linear-gradient") != std::string::npos)
	{
		std::vector<std::string> propertiesTok = splitStringFunc(m_windowFormat.mBackground, '\n');

		// Set new properties string
		std::string sGradientProperties = "";
		std::string sGradientAngle = "";
		std::string sGradientColor = "";

		sGradientColor.append(convertGradientColorToQStyle(m_windowFormat.mBackgroundColor));
		sGradientColor.append(",\n");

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

		m_windowFormat.mBackground = "qlineargradient(" + sGradientProperties + ")";
	}
}

std::string ModBusUIFormatWindowHelper::convertGradientColorToQStyle(const std::string& _cssStyle)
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

std::string ModBusUIFormatWindowHelper::createQtStyleSheet()
{
	std::string backgroundStr = "background: " + m_windowFormat.mBackground;
	std::string borderRadiusStr = "border-radius: " + m_windowFormat.mBorderRadius;
	std::string borderColorStr = "border: " + m_windowFormat.mBorderColorGradient + " " + m_windowFormat.mBorderColor;

	return backgroundStr + ";\n " + borderRadiusStr + ";\n" + borderColorStr + ";";
}
