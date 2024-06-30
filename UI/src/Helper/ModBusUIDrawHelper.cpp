#include<Helper/ModBusUIDrawHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIDrawHelper::ModBusUIDrawHelper(QWidget* parent) :
	ModBusUIHelper(parent),
	m_pPen(nullptr),
	m_pBackground(nullptr),
	m_pTarget(nullptr)
{
	this->resize(parent->width(), parent->height());
}

bool ModBusUIDrawHelper::onInitialize()
{
	m_pPen = new QPen();
	if (!m_pPen)
	{
		MODBUSLOG_ERROR("Failed to create QPen\n");
		return false;
	}

	m_pBackground = new QPixmap();
	if (!m_pBackground)
	{
		MODBUSLOG_ERROR("Failed to create QPixmap\n");
		return false;
	}

	if (!loadBackground(ModBusResource::getInstance()->getMainBGPath().c_str()))
	{
		return false;
	}
	
	m_pTarget = new QRect(0, 0, m_parent->width(), m_parent->height());

	return true;
}

void ModBusUIDrawHelper::onFinalize()
{
	MOD_FREE_MEMORY(m_pBackground)
	MOD_FREE_MEMORY(m_pTarget)
	MOD_FREE_MEMORY(m_pPen)
}

void ModBusUIDrawHelper::onUpdate()
{
	update();
}

void ModBusUIDrawHelper::setPixMap(QPixmap _pixMap)
{
	m_pBackground = &_pixMap;
}

QPixmap* ModBusUIDrawHelper::getPixMap()
{
	return m_pBackground;
}

void ModBusUIDrawHelper::setTarget(QRect _target)
{
	m_pTarget = &_target;
}

QRect* ModBusUIDrawHelper::getTarget()
{
	return m_pTarget;
}

void ModBusUIDrawHelper::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);

	if (!m_pBackground->isNull())
	{
		painter.drawPixmap(*m_pTarget, *m_pBackground, m_pBackground->rect());
	}
}

bool ModBusUIDrawHelper::loadBackground(const char* _filePath)
{
	if (!m_pBackground->load(QString(_filePath)))
	{
		MODBUSLOG_ERROR("Failed to load MainWindow BackGround");
		return false;
	}

	return true;
}
