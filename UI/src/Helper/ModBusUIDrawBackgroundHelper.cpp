#include<Helper/ModBusUIDrawBackgroundHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIDrawBackgroundHelper::ModBusUIDrawBackgroundHelper(QWidget* _target) :
	ModBusUIDrawHelper(_target),
	m_pBackground(nullptr),
	m_pTargetRect(nullptr)
{

}

bool ModBusUIDrawBackgroundHelper::onInitialize(const std::string& _path, const ecComponentType& _componentType)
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

	if (!loadBackground(_path.c_str()))
	{
		return false;
	}
	
	m_pTargetRect = new QRect(0, 0, m_target->width(), m_target->height());

	return true;
}

void ModBusUIDrawBackgroundHelper::onFinalize()
{
	MOD_FREE_MEMORY(m_pBackground)
	MOD_FREE_MEMORY(m_pTargetRect)
	MOD_FREE_MEMORY(m_pPen)
}

void ModBusUIDrawBackgroundHelper::onUpdate()
{
	onDraw();
}

void ModBusUIDrawBackgroundHelper::setPixMap(QPixmap _background)
{
	m_pBackground = &_background;
}

QPixmap* ModBusUIDrawBackgroundHelper::getPixMap()
{
	return m_pBackground;
}

void ModBusUIDrawBackgroundHelper::setTarget(QRect _target)
{
	m_pTargetRect = &_target;
}

QRect* ModBusUIDrawBackgroundHelper::getTarget()
{
	return m_pTargetRect;
}

bool ModBusUIDrawBackgroundHelper::loadBackground(const char* _filePath)
{
	if (!m_pBackground->load(QString(_filePath)))
	{
		MODBUSLOG_ERROR("Failed to load MainWindow BackGround");
		return false;
	}

	return true;
}

void ModBusUIDrawBackgroundHelper::onDraw()
{
	QPainter painter(m_target);

	if (!m_pBackground->isNull())
	{
		painter.drawPixmap(*m_pTargetRect, *m_pBackground, m_pBackground->rect());
	}
}