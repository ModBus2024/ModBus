#include<Component/ModBusImage.h>
#include<Common/ModBusLoggerDef.h>
#include<Helper/ModBusUIFormatHelper.h>

ModBusImage::ModBusImage(QWidget* parent, const std::string& _id) :
	QWidget(parent),
	WidgetBase(_id)
{
	
}

bool ModBusImage::onInitialize(const std::string& _cssStyle)
{
	return true;
}

void ModBusImage::onUpdate()
{

}

void ModBusImage::onFinalize()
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