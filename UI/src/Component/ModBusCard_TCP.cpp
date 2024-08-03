#include<Component/ModBusCard_TCP.h>
#include<Helper/ModBusUIFormatCardHelper.h>
#include<Helper/ModBusUILayoutHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>

ModBusCard_TCP::ModBusCard_TCP(QWidget* parent, Qt::WindowFlags f, const std::string& _id) :
	ModBusCard(parent, f, _id)
{
	m_type = ecComponentType::Card;
}

bool ModBusCard_TCP::onInitialize(const std::string& _cssPath)
{
	if (_cssPath.compare("") == 0)
	{
		MODBUSLOG_ERROR("CSS filepath is empty or invalid!");
		return false;
	}

	m_pFormatHelper = new ModBusUIFormatCardHelper(this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create Draw Helper!");
		return false;
	}

	if (!m_pFormatHelper->onInitialize(_cssPath))
	{
		MODBUSLOG_ERROR("Failed to init Format Helper!");
		return false;
	}

	m_pLayoutHelper = new ModBusUILayoutHelper(this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create Layout Helper!");
		return false;
	}

	if (!m_pLayoutHelper->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init Layout Helper!");
		return false;
	}

	return true;
}

void ModBusCard_TCP::onUpdate()
{

}

void ModBusCard_TCP::onFinalize()
{
	MOD_FREE_MEMORY(m_pFormatHelper)
	MOD_FREE_MEMORY(m_pLayoutHelper)
}

bool ModBusCard_TCP::setStyle()
{
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Format Helper pointer is NULL or Invalid!");
		return false;
	}

	m_pFormatHelper->applyCSSFormatToTarget();

	return true;
}

bool ModBusCard_TCP::addLayout()
{
	stComponentFormat format = m_pFormatHelper->getMainFormat();
	eLayoutDirection direction = format.mLayoutDirection;

	m_pLayoutHelper->createLayout(direction);

	if (!m_pLayoutHelper->applyLayout(direction, format.mLayoutInsidePadding, format.mLayoutOutsidePadding))
	{
		MODBUSLOG_WARNING("Failed to apply layout!");
		return false;
	}
}

std::string ModBusCard_TCP::getStyle()
{
	return m_pFormatHelper->getStyleSheet();
}

bool ModBusCard_TCP::getChilds(CSS_MAP& _cssMap)
{
	return true;
}

bool ModBusCard_TCP::initChilds()
{
	return true;
}
