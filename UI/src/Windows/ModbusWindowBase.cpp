#include<Windows/ModBusWindowBase.h>
#include<Helper/Interface/ModBusUIFormatHelper.h>
#include<Helper/ModBusUILayoutHelper.h>
#include<Common/ModBusDef.h>
#include "./ui_mainwindow.h"

ModBusWindowBase::ModBusWindowBase(QWidget* parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow),
	m_pFormatHelper(nullptr),
	m_pLayoutHelper(nullptr)
{
	ui->setupUi(this);

	this->setFixedSize(MAIN_WINDOW_WIDTH, MAIN_WINDOW_HEIGHT);

	// Hide window's title bar
	setWindowFlag(Qt::FramelessWindowHint);

	this->setAttribute(Qt::WA_TranslucentBackground);
}
