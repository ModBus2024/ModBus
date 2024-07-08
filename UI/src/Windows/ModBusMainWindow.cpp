#include<Windows/ModBusMainWindow.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Helper/ModBusUIDrawBackgroundHelper.h>
//#include<Helper/ModBusUIFormatHelper.h>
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

	//m_pCard = new ModBusCardTCP(this);
	//if (!m_pCard)
	//{
	//	MODBUSLOG_ERROR("Failed to create Menu Card");
	//	return false;
	//}

	//if (!m_pCard->onInitialize())
	//{
	//	MODBUSLOG_ERROR("Failed to init Menu Card!");
	//	return false;
	//}

	//m_pCard->setFixedWidth(this->width()/2);
	//m_pCard->setFixedHeight(this->height()/2);
	//m_pCard->setStyle();
	//m_pCard->raise();

	//ModBusUIFormatHelper* formatHelper = new ModBusUIFormatHelper();
	//formatHelper->onInitialize(ModBusResource::getInstance()->getCSSCardTCPPath());

	//QPushButton* m_test = new QPushButton(this);

	//std::string style = *formatHelper->getFrames().begin();
	//m_test->setFixedWidth(this->width() / 2.3);
	//m_test->setFixedHeight(this->height() / 2.3);
	//m_test->setStyleSheet(QString(style.c_str()));
	//m_test->raise();
	//QGraphicsBlurEffect blur;
	//blur.setBlurRadius(1000);
	//m_test->setGraphicsEffect(&blur);
	//QRect screenGeometry = this->geometry();
	//int x = (screenGeometry.width() - m_test->width()) / 2;
	//int y = (screenGeometry.height() - m_test->height()) / 2;
	//m_test->move(x, y);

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
