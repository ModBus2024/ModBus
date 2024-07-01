#include<Windows/ModBusMainWindow.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Helper/ModBusUIDrawBackgroundHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Component/ModBusCardTCP.h>

ModBusMainWindow::ModBusMainWindow(QWidget* parent) :
	ModBusWindowBase(parent),
	m_pDrawHelper(nullptr),
	m_pCard(nullptr)
{

}

bool ModBusMainWindow::onInitialize()
{
	m_pDrawHelper = new ModBusUIDrawBackgroundHelper(this);
	if (!m_pDrawHelper)
	{
		MODBUSLOG_ERROR("Failed to create draw helper!");
		return false;
	}

	if (!m_pDrawHelper->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init draw helper!");
		return false;
	}

	m_pCard = new ModBusCardTCP(this);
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

ModBusMainWindow::~ModBusMainWindow()
{
    if (ui)
    {
        delete ui;
        ui = nullptr;
    }
}

