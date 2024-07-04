#include<Helper/ModBusUIFormatHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIFormatHelper::ModBusUIFormatHelper(QWidget* parent) :
	ModBusUIHelper(parent),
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

	if (!m_Buttons.empty())
	{
		m_Buttons.clear();
		std::list<std::string>().swap(m_Buttons);
	}

	if (!m_Frames.empty())
	{
		m_Frames.clear();
		std::list<std::string>().swap(m_Frames);
	}

	if (!m_Texts.empty())
	{
		m_Texts.clear();
		std::list<std::string>().swap(m_Texts);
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
		updateComponentList(selector);
		// Update frame list if selector does not contain any space (which is a style of a frame)
		if (selector.find(' ') == std::string::npos)
		{
			m_Frames.emplace_back((*m_cssMap.begin()).second);
		}
		else if (selector.find(".buttons") != std::string::npos)
		{

		}
	}

	return true;
}

std::unordered_map<std::string, std::string> ModBusUIFormatHelper::getCSSMap() const
{
	return m_cssMap;
}

std::list<std::string> ModBusUIFormatHelper::getButtons() const
{
	return m_Buttons;
}

std::list<std::string> ModBusUIFormatHelper::getFrames() const
{
	return m_Frames;
}

std::list<std::string> ModBusUIFormatHelper::getTexts() const
{
	return m_Texts;
}

void ModBusUIFormatHelper::updateComponentList(const std::string& _header)
{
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
}
