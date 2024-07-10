#include<Helper/Interface/ModBusUIFormatHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIFormatHelper::ModBusUIFormatHelper(QWidget* _target) :
	ModBusUIHelper(_target),
	m_pCSSFile(nullptr),
	m_pTextStream(nullptr)
{

}

bool ModBusUIFormatHelper::onInitialize(const std::string& _path)
{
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
		
		// Call updateComponentList existed in Widget -> This function is belong to concrete class
		updateComponentList(selector);
	}

	return true;
}

std::unordered_map<std::string, std::string> ModBusUIFormatHelper::getCSSMap() const
{
	return m_cssMap;
}
