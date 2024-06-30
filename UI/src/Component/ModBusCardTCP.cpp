#include<Component/ModBusCardTCP.h>
#include<Helper/ModBusUIDrawHelper.h>
#include<Helper/ModBusUIFormatHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusDef.h>


ModBusCardTCP::ModBusCardTCP(QWidget* parent) :
	ModBusCommonShape(parent)
{

}

bool ModBusCardTCP::onInitialize()
{
	m_pDrawHelper = new ModBusUIDrawHelper(this);
	if (!m_pDrawHelper)
	{
		MODBUSLOG_ERROR("Failed to create Draw Helper!");
		return false;
	}

	if (!m_pDrawHelper->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init Draw Helper!");
		return false;
	}

	m_pFormatHelper = new ModBusUIFormatHelper(this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create Draw Helper!");
		return false;
	}

	if (!m_pFormatHelper->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init Format Helper!");
		return false;
	}

	return true;
}

void ModBusCardTCP::onUpdate()
{
	m_pDrawHelper->onUpdate();
}

void ModBusCardTCP::onFinalize()
{
	MOD_FREE_MEMORY(m_pDrawHelper)
	MOD_FREE_MEMORY(m_pFormatHelper)
	//MOD_FREE_MEMORY(m_pLayoutHelper)
}

void ModBusCardTCP::paintEvent(QPaintEvent* event)
{
	
}