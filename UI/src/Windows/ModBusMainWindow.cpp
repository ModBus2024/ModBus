#include<Windows/ModBusMainWindow.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Helper/ModBusUIFormatHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>

ModBusMainWindow::ModBusMainWindow(QWidget* parent, const std::string& _id) :
	ModBusWindowBase(parent, _id)
{

}

bool ModBusMainWindow::onInitialize()
{
	#pragma region Setup Format Helper
	/* Format Helper Setup Start */
	m_pFormatHelper = new ModBusUIFormatHelper(this,  this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create format helper!");
		return false;
	}

	std::string sCSSPath = "";
	ModBusResource::getInstance()->getStylePath(m_id, m_type, sCSSPath);

	if (!m_pFormatHelper->onInitialize(sCSSPath))
	{
		MODBUSLOG_ERROR("Failed to init format helper!");
		return false;
	}
	/* Format Helper Setup Finished */
	#pragma endregion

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

	// Move main window to center of screen after booting process
	centerComponent(this);
	
	return true;
}

void ModBusMainWindow::onUpdate()
{
	// vuchu
	// Will be impl later...	
}

void ModBusMainWindow::onFinalize()
{
	MOD_FREE_MEMORY(m_pFormatHelper)
	MOD_FREE_MEMORY(ui)
}

void ModBusMainWindow::keyPressEvent(QKeyEvent* event)
{
	switch (event->key())
	{
	case Qt::Key::Key_Q:
		ModBusEventHandler::getInstance()->addEvent(ecReceiverId::Screen, new ModBusMethodEvent(ecMethodId::System_Quit));
		break;
	default:
		QWidget::keyPressEvent(event);
		break;
	}
}

void ModBusMainWindow::onShow()
{
	this->show();
}
