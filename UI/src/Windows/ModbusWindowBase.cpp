#include<Windows/ModBusWindowBase.h>
#include<Factory/ModBusWin64Creator.h>
#include<Helper/ModBusUIFormatHelper.h>
#include<Helper/ModBusUILayoutHelper.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>

#include "./ui_mainwindow.h"

extern IModBusCreator* g_ModBusCreator;

ModBusWindowBase::ModBusWindowBase(QWidget* parent, const std::string& _id) :
	QMainWindow(parent),
	WidgetBase(nullptr, _id),
	ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	m_type = ecComponentType::Window;
}

bool ModBusWindowBase::onInitialize(const std::string& _cssPath)
{
#pragma region Setup Format Helper
	/* Format Helper Setup Start */
	m_pFormatHelper = new ModBusUIFormatHelper(this, this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create format helper!");
		return false;
	}

	if (!m_pFormatHelper->onInitialize(_cssPath))
	{
		MODBUSLOG_ERROR("Failed to init format helper!");
		return false;
	}
	/* Format Helper Setup Finished */
#pragma endregion

	stComponentFormat stFormat = m_pFormatHelper->getMainFormat();
	this->setFixedSize(stFormat.mWidth, stFormat.mHeight);

	// Hide window's title bar
	setWindowFlag(Qt::FramelessWindowHint);
	this->setAttribute(Qt::WA_TranslucentBackground);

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
	centerComponent();

	return true;
}
