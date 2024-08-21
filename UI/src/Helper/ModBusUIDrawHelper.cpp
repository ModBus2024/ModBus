#include<Helper/Interface/ModBusUIDrawHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/ModBusDef.h>

ModBusUIDrawHelper::ModBusUIDrawHelper(QWidget* _target, WidgetBase* _ref) :
	ModBusUIHelper(_target, _ref),
	m_pPen(nullptr),
	m_pTarget(nullptr)
{

}
