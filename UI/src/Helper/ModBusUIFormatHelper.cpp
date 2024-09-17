#include<Interface/WidgetBase.h>
#include<Helper/ModBusUIFormatHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/SharedData.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>

ModBusUIFormatHelper::ModBusUIFormatHelper(QWidget* _target, WidgetBase* _ref) :
	ModBusUIHelper(_target, _ref),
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
		MODBUSLOG_ERROR("CSS Path file is empty!");
		return false;
	}

	/* Load CSS Map */
	if (!this->loadCSSMap(_inputStr))
	{
		MODBUSLOG_ERROR("Failed to load CSS map!");
		return false;
	}

	/* Apply main format */
	std::vector<std::string> vProperties = splitStringFunc(m_mainStyle, ';');
	for (auto prop : vProperties)
	{
		this->setTargetFormat(splitStringFunc(prop, ':'));
	}
	// Create Main format's QSS Url
	m_format.mQSSUrl = ModBusEnumDeclare::getInstance()->convertToComponentTypeString(m_ref->getType()) \
														.append("/") \
														.append(m_ref->getId()) \
														.append(".qss");

	/* Get full StyleSheet from main format (Replace image path's placeholder by actual path) */
	if (m_ref->getType() != ecComponentType::Window)
	{
		if (!getStyleSheet())
		{
			MODBUSLOG_ERROR("Cannot get styleSheet for component: %s", m_ref->getId().c_str());
			return false;
		}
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
	if (_properties.at(0).compare("width") == 0)
	{
		m_format.mWidth = stringToNumberFunc(_properties.at(1));
	}
	else if (_properties.at(0).compare("height") == 0)
	{
		m_format.mHeight = stringToNumberFunc(_properties.at(1));
	}
	else if (_properties.at(0).compare("move") == 0)
	{
		std::vector<std::string> token = splitStringFunc(_properties.at(1), ' ');
		m_format.mMoveX = stringToNumberFunc(token.at(0));
		m_format.mMoveY = stringToNumberFunc(token.at(1));
	}
	else if (_properties.at(0).compare("type") == 0)
	{
		MODBUSLOG_INFO("Skip 'type' property!");
	}
	else
	{
		MODBUSLOG_WARNING("Invalid property: %s!", _properties.at(0).c_str());
	}
}

bool ModBusUIFormatHelper::getStyleSheet()
{
	std::string qssFullPath = ModBusResource::getInstance()->getResourcePath() + "\\StyleSheet\\" + m_format.mQSSUrl;
	replaceSubStringFunc(qssFullPath, "/", "\\");
	bool bRtn = true;

	QTextStream* pQSSTextStream = nullptr;
	QFile* pQSSFile = new QFile(QString(qssFullPath.c_str()));
	if (!pQSSFile->open(QFile::Text | QFile::ReadOnly))
	{
		MODBUSLOG_ERROR("Cannot open qssFile!");
		bRtn = false;
	}
	else
	{
		pQSSTextStream = new QTextStream(pQSSFile);

		if (!pQSSTextStream)
		{
			MODBUSLOG_ERROR("Cannot set qss text stream!");
			bRtn = false;
		}
		else
		{
			// Read all contents in css file
			QString styleSheet = pQSSTextStream->readAll();
			pQSSFile->close();

			if ("" == styleSheet)
			{
				MODBUSLOG_WARNING("QSS StyleSheet is Empty! QSS file is empty or something went wrong while read StyleSheet!");
				bRtn = false;
			}
			else
			{
				// Replace BackGround Url in QSS StyleSheet
				std::string sTargetImagePath[5];
				std::string sTargetId = m_ref->getId();
				ecComponentType targetType = m_ref->getType();
				MOD_ERROR err = ModBusResource::getInstance()->getImagePath(sTargetId, targetType, sTargetImagePath);

				if (err == E_OK)
				{
					// Get temp string as std::string class from styleSheet
					std::string sTmp = styleSheet.toStdString();

					// Replace all state as specific image's path
					replaceSubStringFunc(sTmp, DEFAULT_STATE_STR, sTargetImagePath[eState::DEFAULT]);
					replaceSubStringFunc(sTmp, HOVER_STATE_STR, sTargetImagePath[eState::HOVER]);
					replaceSubStringFunc(sTmp, PRESSED_STATE_STR, sTargetImagePath[eState::PRESSED]);
					replaceSubStringFunc(sTmp, LOADING_STATE_STR, sTargetImagePath[eState::LOADING]);
					replaceSubStringFunc(sTmp, DISABLE_STATE_STR, sTargetImagePath[eState::DISABLE]);

					// Covert std::string sTmp back to styleSheet as QString
					styleSheet = QString(sTmp.c_str());

					// Apply styleSheet to main format
					m_format.mStyle = styleSheet;
				}
				else
				{
					MODBUSLOG_ERROR("Failed to get image path for target: %s", sTargetId.c_str());
					bRtn = false;
				}
			}
		}
	}

	// Free memories
	MOD_FREE_MEMORY(pQSSTextStream)
	MOD_FREE_MEMORY(pQSSFile)

	return bRtn;
}

void ModBusUIFormatHelper::activateStyleSheet()
{
	MODBUSLOG_DEBUG("Activate style sheet for: %s", m_ref->getId().c_str());
	m_target->setStyleSheet(m_format.mStyle);
}
