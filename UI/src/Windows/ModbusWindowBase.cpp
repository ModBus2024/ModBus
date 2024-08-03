#include<Windows/ModBusWindowBase.h>

// Factory includes
#include<Factory/ModBusWin64Creator.h>

// Helper includes
#include<Helper/Interface/ModBusUIFormatHelper.h>
#include<Helper/ModBusUILayoutHelper.h>

// Common includes
#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>
#include<Common/ModBusLoggerDef.h>

#include "./ui_mainwindow.h"

extern IModBusCreator* g_ModBusCreator;

ModBusWindowBase::ModBusWindowBase(QWidget* parent, const std::string& _id) :
	QMainWindow(parent),
	IWidgetBase(_id),
	ui(new Ui::MainWindow)
{
	ui->setupUi(this);

	this->setFixedSize(MAIN_WINDOW_WIDTH, MAIN_WINDOW_HEIGHT);

	// Hide window's title bar
	setWindowFlag(Qt::FramelessWindowHint);

	this->setAttribute(Qt::WA_TranslucentBackground);
}

bool ModBusWindowBase::getChilds(CSS_MAP& _cssMap)
{
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
	/* Parse css's rule for each element found in css format file */
	for (auto pair : _cssMap)
	{
		/* Get type's property in origin rule */
		std::vector<std::string> properties = splitStringFunc(pair.second, ';');
		auto typeIdxIter = std::find(properties.begin(), properties.end(), "type: ");
		std::string sTypeRule = (typeIdxIter != properties.end()) ? *typeIdxIter : "";
		if (sTypeRule.compare("") == 0)
		{
			MODBUSLOG_ERROR("Component type is empty or invalid!");
			return false;
		}

		/* Create specified component base on type known */
		std::vector<std::string> tokens = splitStringFunc(sTypeRule, ':');
		ecComponentType componentType = ModBusEnumDeclare::getInstance()->convertToComponentType(tokens[1]);
		IWidgetBase* child = g_ModBusCreator->createComponent(componentType, pair.first.substr(1), this);

		if (!child)
		{
			MODBUSLOG_WARNING("Failed to create child: %s!", ModBusEnumDeclare::getInstance()->convertToComponentTypeString(componentType));
			return false;
		}

		m_childs.emplace_back(stChildInfo(pair.first.substr(1), child, pair.second));
	}

	return true;
}
