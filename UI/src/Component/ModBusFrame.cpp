#include<Component/ModBusFrame.h>
#include<Common/ModBusLoggerDef.h>
#include<Helper/ModBusUIFormatHelper.h>

ModBusFrame::ModBusFrame(QWidget* parent, const std::string& _id, Qt::WindowFlags f) :
	QFrame(parent, f),
	WidgetBase(_id)
{

}

bool ModBusFrame::onInitialize(const std::string& _cssStyle)
{
	return true;
}

void ModBusFrame::onUpdate()
{

}

void ModBusFrame::onFinalize()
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
