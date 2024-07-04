#include<Helper/ModBusUIFormatCardHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIFormatCardHelper::ModBusUIFormatCardHelper(QWidget* parent) :
	ModBusUIFormatHelper(parent),
	m_buttonInCardFormat(""),
	m_textWrapperFormat("")
{

}

void ModBusUIFormatCardHelper::onFinalize()
{
	ModBusUIFormatHelper::onFinalize();

	if (!m_Buttons.empty())
	{
		m_Buttons.clear();
		std::list<std::string>().swap(m_Buttons);
	}

	if (!m_Texts.empty())
	{
		m_Texts.clear();
		std::list<std::string>().swap(m_Texts);
	}
}

void ModBusUIFormatCardHelper::onUpdate()
{
	// Nothing to do at this time!
}

std::list<std::string> ModBusUIFormatCardHelper::getButtons() const
{
	return m_Buttons;
}

std::string ModBusUIFormatCardHelper::getFrames() const
{
	return m_Frames;
}

std::list<std::string> ModBusUIFormatCardHelper::getTexts() const
{
	return m_Texts;
}

void ModBusUIFormatCardHelper::updateComponentList(const std::string& _header)
{
	MODBUSLOG_DEBUG("Parsing format for Card_*** component!");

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
	else if (_header.find(".card-") != std::string::npos)
	{
		m_Frames = m_cssMap[_header];
	}

	MODBUSLOG_DEBUG("Parsing format Done!");
}