#include<Component/ModBusButton.h>
#include<Common/ModBusLoggerDef.h>
#include<Helper/ModBusUIFormatHelper.h>

ModBusButton::ModBusButton(QWidget* parent, const std::string& _id) :
	QPushButton(parent),
	WidgetBase(_id)
{
	m_type = ecComponentType::Button;
}

bool ModBusButton::onInitialize(const std::string& _cssStyle)
{
	return true;
}

void ModBusButton::onUpdate()
{

}

void ModBusButton::onFinalize()
{
	// Free format helper pointer
	m_pFormatHelper->onFinalize();
	MOD_FREE_MEMORY(m_pFormatHelper)

	// Destroy all childs
	MODBUSLOG_DEBUG("Destroy all childs of: %s", m_id.c_str());
	for (auto child : m_childs)
	{
		if (child)
		{
			child->onFinalize();
			delete child;
			child = nullptr;
		}
	}
}
