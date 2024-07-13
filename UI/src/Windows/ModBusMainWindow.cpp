#include<Windows/ModBusMainWindow.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Helper/ModBusUIDrawBackgroundHelper.h>
#include<Helper/ModBusUIFormatCardHelper.h>
#include<Helper/ModBusUILayoutHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Component/ModBusCard_TCP.h>

ModBusMainWindow::ModBusMainWindow(QWidget* parent) :
	ModBusWindowBase(parent),
	m_pDrawHelper(nullptr),
	m_pCard(nullptr)
{

}

bool ModBusMainWindow::onInitialize()
{
	/* Drawing Helper Setup Start */
	m_pDrawHelper = new ModBusUIDrawBackgroundHelper(this);
	if (!m_pDrawHelper)
	{
		MODBUSLOG_ERROR("Failed to create draw helper!");
		return false;
	}

	if (!m_pDrawHelper->onInitialize(ModBusResource::getInstance()->getMainBGPath()))
	{
		MODBUSLOG_ERROR("Failed to init draw helper!");
		return false;
	}
	/* Drawing Helper Setup Finished */

	/* Format Helper Setup Start */
	m_pFormatHelper = new ModBusUIFormatCardHelper(this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create draw helper!");
		return false;
	}

	if (!m_pFormatHelper->onInitialize(ModBusResource::getInstance()->getCSSMainWindowPath()));
	{
		MODBUSLOG_ERROR("Failed to init draw helper!");
		return false;
	}
	/* Format Helper Setup Finished */

	/* Layout Helper Setup Start */
	m_pLayoutHelper = new ModBusUILayoutHelper(this);

	if (!m_pLayoutHelper)
	{
		MODBUSLOG_ERROR("Failed to create layout helper!");
		return false;
	}

	if (!m_pLayoutHelper->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init Layout Helper!");
		return false;
	}
	/* Layout Helper Setup Finished */

	// Components
	m_pCard = new ModBusCard_TCP(this);
	if (!m_pCard)
	{
		MODBUSLOG_ERROR("Failed to create Menu Card");
		return false;
	}

	if (!m_pCard->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init Menu Card!");
		return false;
	}

	// Move main window to center of screen after booting process
	centerWindow();
	
	return true;
}

void ModBusMainWindow::onUpdate()
{
	m_pDrawHelper->onUpdate();
}

void ModBusMainWindow::onFinalize()
{
	MOD_FREE_MEMORY(m_pDrawHelper)
	MOD_FREE_MEMORY(m_pCard)
}

void ModBusMainWindow::getComponentList(CSS_MAP& _cssMap)
{
	//for (auto pair : _cssMap)
	//{

	//}
}

void ModBusMainWindow::centerWindow()
{
	QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
	int x = (screenGeometry.width() - width()) / 2;
	int y = (screenGeometry.height() - height()) / 2;
	move(x, y);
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
	//m_pDrawHelper->onDraw();
	this->show();
}

ModBusMainWindow::~ModBusMainWindow()
{
    if (ui)
    {
        delete ui;
        ui = nullptr;
    }
}

void ModBusMainWindow::paintEvent(QPaintEvent* event)
{
	m_pDrawHelper->onDraw();
}
