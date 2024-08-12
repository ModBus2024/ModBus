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
	WidgetBase(_id),
	ui(new Ui::MainWindow)
{
	ui->setupUi(this);

	this->setFixedSize(MAIN_WINDOW_WIDTH, MAIN_WINDOW_HEIGHT);

	// Hide window's title bar
	setWindowFlag(Qt::FramelessWindowHint);

	this->setAttribute(Qt::WA_TranslucentBackground);
}

bool ModBusWindowBase::makeChildList(CSS_MAP& _cssMap)
{
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
	/* Parse css's rule for each element found in css format file */
	for (auto pair : _cssMap)
	{
		/* Base case: main rule is not a child */
		if (pair.first.compare(".main") == 0 || (pair.first.find("layout-") != std::string::npos && pair.first.find(" ") == std::string::npos))
		{
			MODBUSLOG_INFO("Rule: %s, is not for child -- Skipping...", pair.first.c_str());
			continue;
		}
		else
		{
			// Get child'sId
			std::string sChildId = (pair.first.find(" ") != std::string::npos) ? splitStringFunc(pair.first, ' ').at(1).substr(1) : pair.first.substr(1);
			MODBUSLOG_INFO("Get child's Id: %s", sChildId.c_str());

			/* Get type's property in origin rule */
			std::vector<std::string> properties = splitStringFunc(pair.second, ';');

			// Access to property that contain type of component
			std::string key = "type: ";
			auto iterIndex = std::find_if(properties.begin(), properties.end(), [&key](const std::string& _prop)
				{
					return _prop.find(key) != std::string::npos;
				}
			);
			std::string sTypeRule = (iterIndex != properties.end()) ? *iterIndex : "";
		
			if (sTypeRule.compare("") == 0)
			{
				MODBUSLOG_ERROR("Child: %s -- Component type is empty or invalid!", sChildId.c_str());
				return false;
			}

			/* Create specified component base on known type */
			std::vector<std::string> tokens = splitStringFunc(sTypeRule, ':');
			ecComponentType componentType = ModBusEnumDeclare::getInstance()->convertToComponentType(tokens[1]);
			WidgetBase* child = g_ModBusCreator->createComponent(componentType, sChildId, this);

			if (!child)
			{
				MODBUSLOG_WARNING("Failed to create child: %s!", ModBusEnumDeclare::getInstance()->convertToComponentTypeString(componentType));
				return false;
			}

			m_childs.emplace_back(stChildInfo(sChildId, child, pair.second));
		}
	}

	return true;
}
