#include<Windows/ModBusMainWindow.h>
#include<Event/ModBusEventHandler.h>
#include<Event/ModBusMethodEvent.h>
#include "./ui_mainwindow.h"

ModBusMainWindow::ModBusMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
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

