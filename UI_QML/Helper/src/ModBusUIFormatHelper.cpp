#include<ModBusUIFormatHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/SharedData.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>

ModBusUIFormatHelper::ModBusUIFormatHelper(QObject* parent) :
    ModBusUIHelper(parent),
	m_pCSSFile(nullptr),
    m_pTextStream(nullptr),
    m_mainStyle(""),
	m_format(stComponentFormat())
{

}

bool ModBusUIFormatHelper::onInitialize(const std::string& _inputStr)
{
	/* Get all function pointers that will be used in this method */
	splitStringFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
	replaceSubStringFunc = ModBusSharedData::getInstance()->getReplaceSubString();
	angleToCoordinateFunc = ModBusSharedData::getInstance()->getAngleToCoordinate();
	stringToNumberFunc = ModBusSharedData::getInstance()->getStringtoNumber();

	if (_inputStr.compare("") == 0)
	{
        MODBUSLOG_ERROR("Property folder Path is empty!");
		return false;
	}

    /* Parse all component's properties */

    QStringList fileList;
    // Get all properties files
    QDir propertyDir(QString(_inputStr.c_str()));
    if (propertyDir.exists())
    {
        // Capture files only (Excluded folder)
        fileList = propertyDir.entryList(QDir::Files);
    }
    else
    {
        MODBUSLOG_ERROR("Folder %s does not existed!", _inputStr.c_str());
        return false;
    }

    // Load CSS Map (Need to load all child properties)
    for (QString file : fileList)
    {
        file.prepend("qrc:/Resource/Properties/"); // Get full QRC path

        if (!this->loadCSSMap(file.toStdString()))
        {
            MODBUSLOG_ERROR("Failed to load CSS map!");
            return false;
        }

        // Parse properties
        std::vector<std::string> vProperties = splitStringFunc(m_mainStyle, ';');
        for (auto prop : vProperties)
        {
            this->setTargetFormat(splitStringFunc(prop, ':'));
        }

        // Reset m_mainStyle
        m_mainStyle = "";
    }



	return true;
}

void ModBusUIFormatHelper::onFinalize()
{
	MODBUSLOG_INFO("Cleaning memory for UI Format Helper...");

	if (!m_cssMap.empty())
	{
		m_cssMap.clear();
		std::unordered_map<std::string, std::string>().swap(m_cssMap);
	}

	MOD_FREE_MEMORY(m_pTextStream)
	MOD_FREE_MEMORY(m_pCSSFile)
}

void ModBusUIFormatHelper::onUpdate()
{
	// Nothing to do at this time!
}

bool ModBusUIFormatHelper::loadCSSMap(const std::string& _inputStr)
{
	bool bRtn = true;
	QString styleSheet;

	// If _inputStr is a file path -> Handle css file to get styleSheet
	if (_inputStr.find(".css") != std::string::npos)
	{
		m_pCSSFile = new QFile(QString(_inputStr.c_str()));

		// Tring to open CSS file
		if (!m_pCSSFile->open(QFile::Text | QFile::ReadOnly))
		{
			// If open file css failed -> return error
			MODBUSLOG_ERROR("Failed to open CSS file!");
			bRtn = false;
		}
		else
		{
			// If open file css successfully -> Read all contents in css file and set into styleSheet
			m_pTextStream = new QTextStream(m_pCSSFile);
			styleSheet = m_pTextStream->readAll();
			if ("" == styleSheet)
			{
				MODBUSLOG_WARNING("StyleSheet is Empty! CSS file is empty or something went wrong while read StyleSheet!");
				bRtn = false;
			}
			m_pCSSFile->close();
		}
	}
	// If _inputStr is not a file path -> get styleSheet directly from _inputStr
	else
	{
		styleSheet = QString(_inputStr.c_str());
		if ("" == styleSheet)
		{
			MODBUSLOG_WARNING("StyleSheet is Empty! CSS file is empty or something went wrong while read StyleSheet!");
			bRtn = false;
		}
	}

	// If everything is OK -> load CSS Map
	if (bRtn)
	{
		QRegularExpression ruleRegex(CSS_REGEX_RULE);
		QRegularExpressionMatchIterator iter = ruleRegex.globalMatch(styleSheet);

		while (iter.hasNext())
		{
			QRegularExpressionMatch matchCase = iter.next();
			std::string selector = matchCase.captured(1).trimmed().toStdString();
			std::string rule = matchCase.captured(2).trimmed().toStdString();
			m_cssMap.emplace(selector, rule);
			
			// Set mainStyle for this format
			if (selector.compare(".main") == 0)
			{
				m_mainStyle = rule;
			}
		}
	}

	// Free memories
	MOD_FREE_MEMORY(m_pCSSFile)
	MOD_FREE_MEMORY(m_pTextStream)

	return bRtn;
}

CSS_MAP ModBusUIFormatHelper::getCSSMap() const
{
	return m_cssMap;
}

void ModBusUIFormatHelper::setTargetFormat(const std::vector<std::string>& _properties)
{
    // General
	if (_properties.at(0).compare("width") == 0)
    {
        m_format.mWidth = QString(_properties.at(1).c_str());
	}
	else if (_properties.at(0).compare("height") == 0)
	{
        m_format.mHeight = QString(_properties.at(1).c_str());
	}
	else if (_properties.at(0).compare("move") == 0)
	{
		std::vector<std::string> token = splitStringFunc(_properties.at(1), ' ');
        m_format.mMoveX = QString(token.at(0).c_str());
        m_format.mMoveY = QString(token.at(0).c_str());
	}
    else if (_properties.at[0].compare("background") == 0)
    {
        m_format.mBackground[eState::DEFAULT] = QString(_properties.at(1).c_str());
    }
    else if (_properties.at[0].compare("background-hover") == 0)
    {
        m_format.mBackground[eState::HOVER] = QString(_properties.at(1).c_str());
    }
    // Lable
    else if (_properties.at[0].compare("color") == 0)
    {
        m_format.mColor = QString(_properties.at(1).c_str());
    }
    else if (_properties.at[0].compare("font-family") == 0)
    {
        m_format.mFontFamily = QString(_properties.at(1).c_str());
    }
    else if (_properties.at[0].compare("font-size") == 0)
    {
        m_format.mFontSize = QString(_properties.at(1).c_str());
    }
    else if (_properties.at[0].compare("font-style") == 0)
    {
        m_format.mFontStyle = QString(_properties.at(1).c_str());
    }
    else if (_properties.at[0].compare("font-weight") == 0)
    {
        m_format.mFontWeight = QString(_properties.at(1).c_str());
    }
    else if (_properties.at[0].compare("line-height") == 0)
    {
        m_format.mLineHeight = QString(_properties.at(1).c_str());
    }
    // Image, Icon
    else if (_properties.at[0].compare("source") == 0)
    {
        m_format.mSource = QString(_properties.at(1).c_str());
    }
	else
	{
        MODBUSLOG_WARNING("Invalid property: %s! Skipped!", _properties.at(0).c_str());
	}
}
