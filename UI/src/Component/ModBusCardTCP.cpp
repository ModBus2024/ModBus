#include<Component/ModBusCardTCP.h>
#include<Helper/ModBusUIDrawIconHelper.h>
#include<Helper/ModBusUIFormatCardHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>


ModBusCardTCP::ModBusCardTCP(QWidget* parent) :
	ModBusCommonShape(parent),
	m_pDrawIconHelper(nullptr),
	m_pFormatHelper(nullptr)
{

}

bool ModBusCardTCP::onInitialize()
{
	//m_pDrawIconHelper = new ModBusUIDrawIconHelper(this);
	//if (!m_pDrawIconHelper)
	//{
	//	MODBUSLOG_ERROR("Failed to create Icon Draw Helper!");
	//	return false;
	//}

	//if (!m_pDrawIconHelper->onInitialize())
	//{
	//	MODBUSLOG_ERROR("Failed to init Icon Draw Helper!");
	//	return false;
	//}

	m_pFormatHelper = new ModBusUIFormatCardHelper(this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create Draw Helper!");
		return false;
	}

	if (!m_pFormatHelper->onInitialize(ModBusResource::getInstance()->getCSSCardTCPPath()))
	{
		MODBUSLOG_ERROR("Failed to init Format Helper!");
		return false;
	}

	return true;
}

void ModBusCardTCP::onUpdate()
{

}

void ModBusCardTCP::onFinalize()
{
	MOD_FREE_MEMORY(m_pDrawIconHelper)
	MOD_FREE_MEMORY(m_pFormatHelper)
	//MOD_FREE_MEMORY(m_pLayoutHelper)
}

void ModBusCardTCP::setStyle()
{
	std::string style = m_pFormatHelper->getFrames();
	setStyleSheet(QString(style.c_str()));
}

//void ModBusCardTCP::paintEvent(QPaintEvent* event)
//{
//
//}