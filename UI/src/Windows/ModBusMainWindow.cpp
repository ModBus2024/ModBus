#include<Windows/ModBusMainWindow.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Helper/ModBusUIDrawBackgroundHelper.h>
#include<Helper/ModBusUIFormatCardHelper.h>
#include<Helper/ModBusUILayoutHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Component/ModBusCard_TCP.h>
#include<Component/ModBusButton_Style.h>

ModBusMainWindow::ModBusMainWindow(QWidget* parent) :
	ModBusWindowBase(parent),
	m_pDrawHelper(nullptr),
	m_pCard(nullptr),
	styledButton(nullptr)
{

}

bool ModBusMainWindow::onInitialize()
{
	#pragma region Setup Drawing Helper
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
	#pragma endregion

	#pragma region Setup Format Helper
	/* Format Helper Setup Start */
	m_pFormatHelper = new ModBusUIFormatCardHelper(this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create format helper!");
		return false;
	}

	if (!m_pFormatHelper->onInitialize(ModBusResource::getInstance()->getCSSMainWindowPath()))
	{
		MODBUSLOG_ERROR("Failed to init format helper!");
		return false;
	}
	/* Format Helper Setup Finished */
	#pragma endregion

	#pragma region Setup Layout Helper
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
	#pragma endregion

	styledButton = new ModBusButton_Style(this);
	if (!styledButton->onInitialize(ModBusResource::getInstance()->getCSSMainWindowNextButtonPath()))
	{
		MODBUSLOG_ERROR("Failed to init button!");
		return false;
	}
	
	if (!styledButton->setStyle())
	{
		MODBUSLOG_ERROR("Failed to set style for button!");
		return false;
	}

	centerComponent(styledButton, this);

	// Move main window to center of screen after booting process
	centerComponent(this);

	connect(styledButton, &QPushButton::clicked, this, &ModBusMainWindow::onTestButtonClicked);
	
	return true;
}


void ModBusMainWindow::onUpdate()
{
	m_pDrawHelper->onUpdate();
	styledButton->onUpdate();
}

void ModBusMainWindow::onFinalize()
{
	MOD_FREE_MEMORY(m_pDrawHelper)
	MOD_FREE_MEMORY(m_pCard)
}

void ModBusMainWindow::addLayout()
{

}

void ModBusMainWindow::getComponentList(CSS_MAP& _cssMap)
{
	//for (auto pair : _cssMap)
	//{

	//}
}

void ModBusMainWindow::centerComponent(QWidget* _src, QWidget* _dst)
{
	if (!_src && !_dst)
	{
		MODBUSLOG_ERROR("Source widget and Dest Widget is invalid!");
		return;
	}

	QRect screenGeometry = (_dst == nullptr) ? QApplication::primaryScreen()->geometry() : _dst->geometry();

	int x = (screenGeometry.width() - _src->width()) / 2;
	int y = (screenGeometry.height() - _src->height()) / 2;
	_src->move(x, y);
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

void ModBusMainWindow::onTestButtonClicked()
{
	MODBUSLOG_DEBUG("Button next Clicked!!!");
}
