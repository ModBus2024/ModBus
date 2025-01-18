#include<Component/ModBusFrame.h>
#include<Common/ModBusLoggerDef.h>
#include<Helper/ModBusUIFormatHelper.h>

ModBusFrame::ModBusFrame(QWidget* parent, WidgetBase* _ref, const std::string& _id, Qt::WindowFlags f) :
	QFrame(parent, f),
	WidgetBase(_ref, _id)
{
	m_type = ecComponentType::Frame;
}

bool ModBusFrame::onInitialize(const std::string& _cssStyle)
{
	/* Format Helper Setup Start */
	m_pFormatHelper = new ModBusUIFormatHelper(this, this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create format helper!");
		return false;
	}

	if (!m_pFormatHelper->onInitialize(_cssStyle))
	{
		MODBUSLOG_ERROR("Failed to init format helper!");
		return false;
	}
	/* Format Helper Setup Finished */
#pragma endregion

	stComponentFormat stFormat = m_pFormatHelper->getMainFormat();
	this->setFixedSize(stFormat.mWidth, stFormat.mHeight);

	CSS_MAP cssMap = m_pFormatHelper->getCSSMap();
	if (cssMap.size() == 0)
	{
		MODBUSLOG_ERROR("CSS Map is empty or failed to get!");
		return false;
	}

	/* Collect all component that is child of main window */
	if (!makeChildList(cssMap))
	{
		MODBUSLOG_ERROR("Failed to get child list!");
		return false;
	}

	if (!initChilds())
	{
		MODBUSLOG_ERROR("Failed to init childs!");
		return false;
	}

	// Activate styleSheet
	m_pFormatHelper->activateStyleSheet();

	// Apply layout
	(void)applyLayout();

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
