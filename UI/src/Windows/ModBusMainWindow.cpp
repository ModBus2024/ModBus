#include<Windows/ModBusMainWindow.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include<Helper/ModBusUIDrawHelper.h>
#include<Common/ModBusLoggerDef.h>
#include "./ui_mainwindow.h"

ModBusMainWindow::ModBusMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),
	m_pDrawHelper(nullptr)
{
    ui->setupUi(this);
}

bool ModBusMainWindow::onInitialize()
{
	if (!m_pDrawHelper)
	{
		m_pDrawHelper = new ModBusUIDrawHelper(this);
		if (!m_pDrawHelper)
		{
			MODBUSLOG_ERROR("Failed to create draw helper!");
			return false;
		}
	}

	if (!m_pDrawHelper->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init draw helper!");
		return false;
	}
	
	return true;
}

void ModBusMainWindow::onUpdate()
{
	m_pDrawHelper->onUpdate();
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

