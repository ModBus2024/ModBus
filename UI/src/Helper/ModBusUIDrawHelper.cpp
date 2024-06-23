#include<Helper/ModBusUIDrawHelper.h>

ModBusUIDrawHelper::ModBusUIDrawHelper(QWidget* parent) :
	ModBusUIHelper(parent),
	m_pPen(nullptr),
	m_pPainter(nullptr),
	m_pBackground(nullptr),
	m_pTarget(nullptr)
{

}

bool ModBusUIDrawHelper::onInitialize()
{
	m_pPen = new QPen();
	if (!m_pPen)
	{
		qDebug() << "Failed to create QPen\n";
		return false;
	}

	m_pPainter = new QPainter();
	if (!m_pPainter)
	{
		qDebug() << "Failed to create QPainter\n";
		return false;
	}

	m_pBackground = new QPixmap();
	if (!m_pBackground)
	{
		qDebug() << "Failed to create QPixmap\n";
		return false;
	}

	//m_pBackground->load();
	
	return true;
}
