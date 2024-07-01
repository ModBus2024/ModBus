#include<Helper/ModBusUIDrawHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIDrawHelper::ModBusUIDrawHelper(QWidget* parent) :
	ModBusUIHelper(parent),
	m_pPen(nullptr),
	m_pTarget(nullptr)
{
	this->resize(parent->width(), parent->height());
}
