#include<Component/Interface/ModBusButton.h>
#include<Common/ModBusLoggerDef.h>

ModBusButton::ModBusButton(QWidget* parent, const std::string& _id) :
	QPushButton(parent),
	m_pFormatHelper(nullptr),
	m_pLayoutHelper(nullptr),
	m_id(_id)
{

}

void ModBusButton::setType(const ecComponentType& _type)
{
	if (ecComponentType::None == _type || ecComponentType::MAX == _type)
	{
		MODBUSLOG_WARNING("-- Failed to set type -- Type is None or invalid value!");
		return;
	}

	m_type = _type;
}
