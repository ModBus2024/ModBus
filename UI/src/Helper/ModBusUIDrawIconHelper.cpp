#include<Helper/ModBusUIDrawIconHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIDrawIconHelper::ModBusUIDrawIconHelper(QWidget* parent) :
	ModBusUIDrawHelper(parent),
	m_pIcon(nullptr)
{

}

bool ModBusUIDrawIconHelper::onInitialize()
{
	m_pPen = new QPen();
	if (!m_pPen)
	{
		MODBUSLOG_ERROR("Failed to create QPen\n");
		return false;
	}

	m_pIcon = new QPixmap();
	if (!m_pIcon)
	{
		MODBUSLOG_ERROR("Failed to create QPixmap\n");
		return false;
	}

	if (!loadIcons(m_pIcon, ModBusResource::getInstance()->getMainBGPath().c_str()))
	{
		return false;
	}
	
	m_pTarget = new QRect(0, 0, m_parent->width(), m_parent->height());

	return true;

}

void ModBusUIDrawIconHelper::onFinalize()
{

}

void ModBusUIDrawIconHelper::onUpdate()
{

}

void ModBusUIDrawIconHelper::paintEvent(QPaintEvent* event)
{

}

bool ModBusUIDrawIconHelper::loadIcons(QPixmap*& _pIcon, const char* _filePath)
{
	if (!_pIcon->load(QString(_filePath)))
	{
		MODBUSLOG_ERROR("Failed to load icon image");
		return false;
	}

	return true;
}

void ModBusUIDrawIconHelper::onDraw()
{

}

void ModBusUIDrawIconHelper::setPixMap(QPixmap _icon)
{
	m_pIcon = &_icon;
}

QPixmap* ModBusUIDrawIconHelper::getPixMap()
{
	return m_pIcon;
}

void ModBusUIDrawIconHelper::setTarget(QRect _target)
{
	m_pTarget = &_target;
}

QRect* ModBusUIDrawIconHelper::getTarget()
{
	return m_pTarget;
}
