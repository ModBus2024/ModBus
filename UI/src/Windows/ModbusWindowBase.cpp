#include<Windows/ModBusWindowBase.h>

#include<Factory/ModBusWin64Creator.h>

#include<Helper/Interface/ModBusUIFormatHelper.h>
#include<Helper/ModBusUILayoutHelper.h>

#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>
#include<Common/ModBusLoggerDef.h>

#include "./ui_mainwindow.h"

extern IModBusCreator* g_ModBusCreator;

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

bool ModBusWindowBase::getComponentList(CSS_MAP& _cssMap)
{
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
	for (auto pair : _cssMap)
	{
		std::vector<std::string> tokens = splitStringFunc(pair.second, ':');
		ecComponentType componentType = ModBusEnumDeclare::getInstance()->convertToComponentType(tokens[1]);
		QWidget* component = g_ModBusCreator->createComponent(componentType, this);

		if (!component)
		{
			MODBUSLOG_WARNING("Failed to create component: %s!", ModBusEnumDeclare::getInstance()->convertToComponentTypeString(componentType));
			return false;
		}

		m_componentList.emplace(pair.first.substr(1), component);
	}

	return true;
}
