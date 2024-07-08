#include<Helper/Interface/ModBusUIDrawHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIDrawHelper::ModBusUIDrawHelper(QWidget* _target) :
	ModBusUIHelper(_target),
	m_pPen(nullptr),
	m_pTarget(nullptr)
{

}
