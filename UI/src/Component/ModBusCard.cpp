#include<Component/Interface/ModBusCard.h>
#include<Common/ModBusLoggerDef.h>

ModBusCard::ModBusCard(QWidget* parent, Qt::WindowFlags f, const std::string& _id) :
	QFrame(parent, f),
	m_pFormatHelper(nullptr),
	m_pLayoutHelper(nullptr),
	m_id(_id)
{

}

void ModBusCard::setType(const ecComponentType& _type)
{
	if (ecComponentType::None == _type || ecComponentType::MAX == _type)
	{
		MODBUSLOG_WARNING("-- Failed to set type -- Type is None or invalid value!");
		return;
	}

	m_type = _type;
}

