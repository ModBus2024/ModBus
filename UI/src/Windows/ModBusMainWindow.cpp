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

ModBusMainWindow::ModBusMainWindow(QWidget* parent, const std::string& _id) :
	ModBusWindowBase(parent, _id)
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


	QWidget* container = new QWidget(this);
	container->setGeometry(0, 0, this->width(), this->height());
	QVBoxLayout* layout = new QVBoxLayout(container);

	QString styleSheet = QString("QPushButton {\n\
	border-image: url(D:/ModBus_Project/ModBus/Resource/Image/Background/button-method-tcp.png)  0 0 0 0 stretch stretch;\n\
	border: none;\n\
	}\
	QPushButton:hover {\n\
	border-image: url(D:/ModBus_Project/ModBus/Resource/Image/Background/button-method-tcp-hovered-1.png)  0 0 0 0 stretch stretch;\n\
	border: none;\n\
	}");

	QString styleSheet1 = QString("QPushButton {\n\
	border-image: url(D:/ModBus_Project/ModBus/Resource/Image/Background/button-method-serial.png)  0 0 0 0 stretch stretch;\n\
	border: none;\n\
	}\
	QPushButton:hover {\n\
	border-image: url(D:/ModBus_Project/ModBus/Resource/Image/Background/button-method-serial-hovered.png)  0 0 0 0 stretch stretch;\n\
	border: none;\n\
}");

	layout->setContentsMargins(QMargins(40, 0, 492, 584));

	QPushButton* button = new QPushButton(this);
	button->setStyleSheet(styleSheet);
	button->setMinimumSize(768, 252);
	button->setMaximumSize(768, 252);
	button->move(40, 88);

	QPushButton* button1 = new QPushButton(this);
	button1->setStyleSheet(styleSheet1);
	button1->setMinimumSize(768, 252);
	button1->setMaximumSize(768, 252);
	button1->move(40, 372);

	//button1->move(0, button1->height() + 32);

	//#pragma region Setup Format Helper
	///* Format Helper Setup Start */
	//m_pFormatHelper = new ModBusUIFormatCardHelper(this);
	//if (!m_pFormatHelper)
	//{
	//	MODBUSLOG_ERROR("Failed to create format helper!");
	//	return false;
	//}

	//if (!m_pFormatHelper->onInitialize(ModBusResource::getInstance()->getCSSMainWindowPath()))
	//{
	//	MODBUSLOG_ERROR("Failed to init format helper!");
	//	return false;
	//}
	///* Format Helper Setup Finished */
	//#pragma endregion

	//CSS_MAP cssMap = m_pFormatHelper->getCSSMap();
	//if (cssMap.size() == 0)
	//{
	//	MODBUSLOG_ERROR("CSS Map is empty or failed to get!");
	//	return false;
	//}

	///* Collect all component that is child of main window */
	//if (!ModBusWindowBase::makeChildList(cssMap))
	//{
	//	MODBUSLOG_ERROR("Failed to get child list!");
	//	return false;
	//}

	//if (!initChilds())
	//{
	//	MODBUSLOG_ERROR("Failed to init childs!");
	//	return false;
	//}

	//#pragma region Setup Layout Helper
	///* Layout Helper Setup Start */
	//m_pLayoutHelper = new ModBusUILayoutHelper(this, dynamic_cast<WidgetBase*>(this));
	//if (!m_pLayoutHelper)
	//{
	//	MODBUSLOG_ERROR("Failed to create layout helper!");
	//	return false;
	//}

	//if (!m_pLayoutHelper->onInitialize())
	//{
	//	MODBUSLOG_ERROR("Failed to init Layout Helper!");
	//	return false;
	//}
	///* Layout Helper Setup Finished */
	//#pragma endregion
	// Move main window to center of screen after booting process
	centerComponent(this);
	
	return true;
}

void ModBusMainWindow::onUpdate()
{
	m_pDrawHelper->onUpdate();
}

void ModBusMainWindow::onFinalize()
{
	MOD_FREE_MEMORY(m_pDrawHelper)
	MOD_FREE_MEMORY(ui)
}

bool ModBusMainWindow::addLayout()
{
	return true;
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

void ModBusMainWindow::paintEvent(QPaintEvent* event)
{
	m_pDrawHelper->onDraw();
}

void ModBusMainWindow::onTestButtonClicked()
{
	MODBUSLOG_DEBUG("Button next Clicked!!!");
}

bool ModBusMainWindow::initChilds()
{
	/* Init all components */
	bool bRet = true;
	for (auto& child : m_childs)
	{
		if (child.mChild->m_type == ecComponentType::None || child.mChild->m_type == ecComponentType::MAX)
		{
			MODBUSLOG_WARNING("Invalid component type: %s", child.mId.c_str());
			bRet = false;
			continue;
		}

		if (child.mChild->m_type == ecComponentType::TextImage || child.mChild->m_type == ecComponentType::Icon)
		{
			if (!child.mChild->onInitialize(child.mStyle))
			{
				MODBUSLOG_WARNING("Failed to init component: %s", child.mId.c_str());
				bRet = false;
			}
		}
		else
		{
			/* Need to implement Button, Card initialization */
			std::string cssPath = ModBusResource::getInstance()->getStylePath(child.mId, child.mChild->m_type);
			if (cssPath.compare("") == 0)
			{
				MODBUSLOG_WARNING("Failed to get child's cssPath! CSS path is empty!");
				bRet = false;
			}
			if (!child.mChild->onInitialize(cssPath))
			{
				MODBUSLOG_WARNING("Failed to init component: %s", child.mId.c_str());
				bRet = false;
			}
		}
	}

	if (!bRet)
	{
		MODBUSLOG_ERROR("Failed to init childs!");
	}

	return bRet;
}

bool ModBusMainWindow::setStyle()
{
	return true;
}

std::string ModBusMainWindow::getStyle()
{
	return m_pFormatHelper->getStyleSheet();
}

void ModBusMainWindow::setType(const ecComponentType& _type)
{
	m_type = _type;
}
