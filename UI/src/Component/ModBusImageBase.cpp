#include<Component/Interface/ModBusImageBase.h>
#include<Helper/Interface/ModBusUIDrawHelper.h>
#include<Common/ModBusLoggerDef.h>

ModBusImageBase::ModBusImageBase(QWidget* parent, const std::string& _id) :
	QWidget(parent),
	m_id(_id),
	m_pDrawHelper(nullptr)
{
	
}

void ModBusImageBase::setType(const ecComponentType& _type)
{
	if (ecComponentType::None == _type || ecComponentType::MAX == _type)
	{
		MODBUSLOG_WARNING("-- Failed to set type -- Type is None or invalid value!");
		return;
	}

	m_type = _type;
}