#include<Helper/Interface/ModBusUIFormatHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/SharedData.h>
#include<Common/ModBusDef.h>

ModBusUIFormatHelper::ModBusUIFormatHelper(QWidget* _target, WidgetBase* _ref) :
	ModBusUIHelper(_target, _ref),
	m_pCSSFile(nullptr),
	m_pTextStream(nullptr),
	m_mainStyle(""),
	m_format(stComponentFormat())
{

}

bool ModBusUIFormatHelper::onInitialize(const std::string& _path)
{
	// Get all function pointers that will be used in this method
	splitStringFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
	replaceSubStringFunc = ModBusSharedData::getInstance()->getReplaceSubString();
	angleToCoordinateFunc = ModBusSharedData::getInstance()->getAngleToCoordinate();
	stringToNumberFunc = ModBusSharedData::getInstance()->getStringtoNumber();

	if (_path.compare("") == 0)
	{
		MODBUSLOG_ERROR("CSS Path file is empty!");
		return false;
	}

	if (!this->loadCSSMap(_path))
	{
		MODBUSLOG_ERROR("Failed to load CSS map!");
		return false;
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

bool ModBusUIFormatHelper::loadCSSMap(const std::string& _CSSPath)
{
	m_pCSSFile = new QFile(QString(_CSSPath.c_str()));
	if (!m_pCSSFile->open(QFile::Text | QFile::ReadOnly))
	{
		MODBUSLOG_ERROR("Failed to open CSS file!");
		return false;
	}

	m_pTextStream = new QTextStream(m_pCSSFile);

	// Read all contents in css file
	QString styleSheet = m_pTextStream->readAll();

	if ("" == styleSheet)
	{
		MODBUSLOG_WARNING("StyleSheet is Empty! CSS file is empty or something went wrong while read StyleSheet!");
		return false;
	}

	m_pCSSFile->close();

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

	return true;
}

CSS_MAP ModBusUIFormatHelper::getCSSMap() const
{
	return m_cssMap;
}
