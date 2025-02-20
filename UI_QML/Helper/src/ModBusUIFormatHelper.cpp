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
	m_format(stComponentFormat())
{

}

bool ModBusUIFormatHelper::onInitialize(const std::string& _path)
{
    MODBUSLOG_INFO("ModBusUIFormatHelper -- onInitialize");

	/* Get all function pointers that will be used in this method */
	splitStringFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
    replaceSubStringFunc = ModBusSharedData::getInstance()->getReplaceSubString();
	stringToNumberFunc = ModBusSharedData::getInstance()->getStringtoNumber();

    if (_path.compare("") == 0)
	{
        MODBUSLOG_ERROR("Property folder Path is empty!");
		return false;
    }

    QStringList fileList;
    // Get all properties files
    // File path as argument should be: :/Resource/Properties instead of qrc:/Resource/Properties
    QDir propertyDir(QString(_path.c_str()));
    if (propertyDir.exists())
    {
        // Capture files only (Excluded folder)
        fileList = propertyDir.entryList(QDir::Files);
    }
    else
    {
        MODBUSLOG_ERROR("Folder %s does not existed!", _path.c_str());
        return false;
    }

    for (QString file : fileList)
    {
        file.prepend(":/Resource/Properties/"); // Get full QRC path
        if (!this->loadProperty(file.toStdString()))
        {
            MODBUSLOG_ERROR("Failed to load property!");
            return false;
        }
    }

	return true;
}

bool ModBusUIFormatHelper::loadProperty(const std::string &_filePath)
{
    /* Parse all component's properties */
    MODBUSLOG_INFO("ModBusUIFormatHelper -- loadProperty");

    if (_filePath.compare("") == 0)
    {
        MODBUSLOG_WARNING("--loadProperty-- Properties file path is empty! Skipped!");
        return false;
    }

    // Load CSS Map (Need to load all child properties)
    if (!this->loadCSSMap(_filePath))
    {
        MODBUSLOG_ERROR("Failed to load CSS map!");
        return false;
    }

    // Parse properties
    for (auto pair : m_cssMap)
    {
        // Set m_format
        std::vector<std::string> vProperties = splitStringFunc(pair.second, ';');
        for (auto prop : vProperties)
        {
            this->setTargetFormat(splitStringFunc(prop, ':'));
        }

        // Mapping component's Id with specific format
        m_propertyMap.emplace(QString::fromStdString(pair.first.substr(1)), m_format);

        // Reset m_format
        m_format = stComponentFormat();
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
    MODBUSLOG_INFO("ModBusUIFormatHelper -- loadCSSMap");
    MODBUSLOG_INFO("ModBusUIFormatHelper -- loadCSSMap -- File: %s", _inputStr.c_str());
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

        QRegularExpression ruleRegex(CSS_REGEX_RULE);
        QRegularExpressionMatchIterator iter = ruleRegex.globalMatch(styleSheet);

        while (iter.hasNext())
        {
            QRegularExpressionMatch matchCase = iter.next();
            std::string selector = matchCase.captured(1).trimmed().toStdString();
            std::string rule = matchCase.captured(2).trimmed().toStdString();
            m_cssMap.emplace(selector, rule);
        }
    }
    else
    {
        MODBUSLOG_ERROR("--loadCSSMap-- File is not a css file! Skipped!");
        bRtn = false;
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
        // Trim the last px in width property loaded from CSS file
        std::string sNumberic = _properties.at(1);
        replaceSubStringFunc(sNumberic, "px", "");
        m_format.mWidth = QString::fromStdString(sNumberic);
	}
	else if (_properties.at(0).compare("height") == 0)
	{
        // Trim the last px in heigh property loaded from CSS file
        std::string sNumberic = _properties.at(1);
        replaceSubStringFunc(sNumberic, "px", "");
        m_format.mHeight = QString::fromStdString(sNumberic);
	}
	else if (_properties.at(0).compare("move") == 0)
	{
		std::vector<std::string> token = splitStringFunc(_properties.at(1), ' ');
        m_format.mMoveX = QString::fromStdString(token.at(0));
        m_format.mMoveY = QString::fromStdString(token.at(1));
    }
    // Lable
    else if (_properties.at(0).compare("color") == 0)
    {
        m_format.mColor = QString::fromStdString(_properties.at(1));
    }
    else if (_properties.at(0).compare("font-family") == 0)
    {
        m_format.mFontFamily = QString::fromStdString(_properties.at(1));
    }
    else if (_properties.at(0).compare("font-size") == 0)
    {
        m_format.mFontSize = QString::fromStdString(_properties.at(1));
    }
    else if (_properties.at(0).compare("font-style") == 0)
    {
        m_format.mFontStyle = QString::fromStdString(_properties.at(1));
    }
    else if (_properties.at(0).compare("font-weight") == 0)
    {
        m_format.mFontWeight = QString::fromStdString(_properties.at(1));
    }
    else if (_properties.at(0).compare("line-height") == 0)
    {
        m_format.mLineHeight = QString::fromStdString(_properties.at(1));
    }
    else if (_properties.at(0).compare("text") == 0)
    {
        m_format.mLineHeight = QString::fromStdString(_properties.at(1));
    }
    // Image, Icon
    else if (_properties.at(0).compare("source") == 0)
    {
        // Add Prefix into Image Source Path
        std::string sFullSourcePath = "qrc:/" + _properties.at(1);
        m_format.mSource[eState::DEFAULT] = QString::fromStdString(sFullSourcePath);
    }
    else if (_properties.at(0).compare("source-hover") == 0)
    {
        // Add Prefix into Image Source Path
        std::string sFullSourcePath = "qrc:/" + _properties.at(1);
        m_format.mSource[eState::HOVER] = QString::fromStdString(sFullSourcePath);
    }
    else if (_properties.at(0).compare("padding") == 0)
    {
        // Split raw data to token vector: 0 0 0 0 -> std::vector : {0, 0, 0, 0}
        std::vector<std::string> vToken = splitStringFunc(_properties.at(1), ' ');
        // Assign specified padding into m_format via Padding Index (ModBusUIFormatHelper::ePadding)
        m_format.mTopPadding = std::stod(vToken.at(ePadding::TOP_PADDING));
        m_format.mLeftPadding = std::stod(vToken.at(ePadding::LEFT_PADDING));
        m_format.mBottomPadding = std::stod(vToken.at(ePadding::BOTTOM_PADDING));
        m_format.mRightPadding = std::stod(vToken.at(ePadding::RIGHT_PADDING));
    }
    else if (_properties.at(0).compare("type") == 0)
    {
        // Get component type form string
        m_format.mType = ModBusEnumDeclare::getInstance()->convertToComponentType(_properties.at(1));

        if (m_format.mType == ecComponentType::None || m_format.mType == ecComponentType::MAX)
        {
            MODBUSLOG_WARNING("--setTargetFormat-- ComponentType: %s is Invalid!", _properties.at(1).c_str());
        }
    }
    else if (_properties.at(0).compare("spacing") == 0)
    {
        m_format.mSpacing = QString::fromStdString(_properties.at(1));
    }
	else
	{
        MODBUSLOG_WARNING("Invalid property: %s! Skipped!", _properties.at(0).c_str());
	}
}

QString ModBusUIFormatHelper::getProperty(const QString& _componentId, const int& _propId, const int& _state)
{
    // Get component format by id
    QString sResult = "";
    stComponentFormat format;

    PROPERTY_MAP::iterator pIter = m_propertyMap.find(_componentId);

    if (pIter != m_propertyMap.end())
    {
        // If _componentId is existed in propertyMap
        format = pIter->second;

        switch (_propId) {
        case PropertyIndex::X:
        {
            sResult = format.mMoveX;
            break;
        }
        case PropertyIndex::Y:
        {
            sResult = format.mMoveY;
            break;
        }
        case PropertyIndex::Width:
        {
            sResult = format.mWidth;
            break;
        }
        case PropertyIndex::Height:
        {
            sResult = format.mHeight;
            break;
        }
        case PropertyIndex::Source:
        {
            sResult = format.mSource[static_cast<int>(_state)];
            break;
        }
        case PropertyIndex::FontFamily:
        {
            sResult = format.mFontFamily;
            break;
        }
        case PropertyIndex::FontSize:
        {
            sResult = format.mFontFamily;
            break;
        }
        case PropertyIndex::FontStyle:
        {
            sResult = format.mFontStyle;
            break;
        }
        case PropertyIndex::FontWeight:
        {
            sResult = format.mFontWeight;
            break;
        }
        case PropertyIndex::LineHeight:
        {
            sResult = format.mLineHeight;
            break;
        }
        case PropertyIndex::Text:
        {
            sResult = format.mText;
            break;
        }
        case PropertyIndex::Color:
        {
            sResult = format.mColor;
            break;
        }
        case PropertyIndex::Spacing:
        {
            sResult = format.mSpacing;
            break;
        }
        default:
            MODBUSLOG_WARNING("--getProperty-- Unknown Property Index!");
            break;
        }
    }
    else
    {
        MODBUSLOG_ERROR("Cannot find format for component: %s", _componentId.toStdString().c_str());
    }

    return sResult;
}

double ModBusUIFormatHelper::getPadding(const QString& _componentId, const int& _paddingId)
{
    double nResult = 0;
    stComponentFormat format;
    PROPERTY_MAP::iterator pIter = m_propertyMap.find(_componentId);
    if (pIter != m_propertyMap.end())
    {
        format = pIter->second;
        switch (_paddingId)
        {
        case ePadding::TOP_PADDING:
        {
            nResult = format.mTopPadding;
            break;
        }
        case ePadding::LEFT_PADDING:
        {
            nResult = format.mLeftPadding;
            break;
        }
        case ePadding::BOTTOM_PADDING:
        {
            nResult = format.mBottomPadding;
            break;
        }
        case ePadding::RIGHT_PADDING:
        {
            nResult = format.mRightPadding;
            break;
        }
        default:
            MODBUSLOG_WARNING("--getPadding-- Padding id: %d is invalid", _paddingId);
            break;
        }
    }

    return nResult;
}

double ModBusUIFormatHelper::getWindowSize(const int& _sizeId)
{
    double nResult = 0;
    switch (_sizeId)
    {
    case 0:
        nResult = MAIN_WINDOW_WIDTH;
        break;
    case 1:
        nResult = MAIN_WINDOW_HEIGHT;
        break;
    default:
        MODBUSLOG_WARNING("--getWindowSize-- Size Id %d is Invalid Id!", _sizeId);
        break;
    }

    return nResult;
}
