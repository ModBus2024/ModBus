#include<Component/ModBusTextImage.h>

// Common headers
#include<Common/ModBusDef.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/SharedData.h>
#include<Common/ModBusResource.h>

// Helper headers
#include<Helper/ModBusUIDrawBackgroundHelper.h>

ModBusTextImage::ModBusTextImage(QWidget* parent, const std::string& _id) :
	ModBusImageBase(parent, _id)
{
	m_type = ecComponentType::TextImage;
}

bool ModBusTextImage::onInitialize(const std::string& _cssRule)
{
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStrFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
	COMOD_ALGORITHM_COMMON_STRINGTONUMBER strToNumFunc = ModBusSharedData::getInstance()->getStringtoNumber();

	if (!splitStrFunc || !strToNumFunc)
	{
		MODBUSLOG_ERROR("Failed to get function pointer!");
		return false;
	}

	// Parse css's rule to list of single piece (seperate by ';' symbol)
	std::vector<std::string> properties = splitStrFunc(_cssRule, ';');

	if (properties.empty())
	{
		MODBUSLOG_ERROR("CSS rule is empty! Failed to get image format!");
		return false;
	}

	/* Create widget's main format from list of single rule */
	for (auto prop : properties)
	{
		std::vector<std::string> tokens = splitStrFunc(prop, ':');
		if (tokens[0].compare("height") == 0)
		{
			m_format.mHeight = strToNumFunc(tokens[1]);
		}
		else if (tokens[0].compare("width") == 0)
		{
			m_format.mWidth = strToNumFunc(tokens[1]);
		}
		else if (tokens[0].compare("url") == 0)
		{
			m_format.mBGUrl = ModBusResource::getInstance()->getImagePath(tokens[1]);
		}
		else if (tokens[0].compare("padding") == 0)
		{
			std::vector<std::string> paddingArr = splitStrFunc(tokens[1], ',');
			double* pivot = m_format.mContentMargin;
			for (auto padding : paddingArr)
			{
				*pivot = strToNumFunc(padding);
				pivot++;
			}
		}
		else if (tokens[0].compare("margin") == 0)
		{
			std::vector<std::string> paddingArr = splitStrFunc(tokens[1], ',');
			double* pivot = m_format.mMargin;
			for (auto padding : paddingArr)
			{
				*pivot = strToNumFunc(padding);
				pivot++;
			}
		}
		else
		{
			MODBUSLOG_WARNING("Type: %s -- does not supported yet!", tokens[0].c_str());
		}
	}

	/* Check format is valid or not */
	if (m_format.mWidth == 0 || m_format.mHeight == 0)
	{
		MODBUSLOG_WARNING("Width and Height of component is invalid!");
		return false;
	}

	/* Set base size for component */
	setBaseSize(m_format.mWidth, m_format.mHeight);

	if (!(m_pDrawHelper = new ModBusUIDrawBackgroundHelper(this)))
	{
		MODBUSLOG_ERROR("Failed to allcate Draw Helper!");
		return false;
	}

	if (!m_pDrawHelper->onInitialize(m_format.mBGUrl))
	{
		MODBUSLOG_ERROR("Failed to init Draw Helper!");
		return false;
	}

	return true;
}

void ModBusTextImage::onFinalize()
{
	MOD_FREE_MEMORY(m_pDrawHelper)
}

void ModBusTextImage::onUpdate()
{
	m_pDrawHelper->onUpdate();
}

std::string ModBusTextImage::getStyle()
{
	// Image does not need to apply style sheet
	return "";
}
