#include<Component/ModBusButton_Style.h>
#include<Helper/ModBusUIFormatButtonHelper.h>
#include<Helper/ModBusUILayoutHelper.h>
#include<Helper/ModBusUIDrawBackgroundHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>

ModBusButton_Style::ModBusButton_Style(QWidget* parent, const std::string& _id) :
	ModBusButton(parent, _id)
{
	m_type = ecComponentType::Style_Button;
}

bool ModBusButton_Style::onInitialize(const std::string& _cssPath)
{
	if (_cssPath.compare("") == 0)
	{
		MODBUSLOG_ERROR("CSS filepath is empty or invalid!");
		return false;
	}

	m_pFormatHelper = new ModBusUIFormatButtonHelper(this);
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Failed to create Draw Helper!");
		return false;
	}

	if (!m_pFormatHelper->onInitialize(_cssPath))
	{
		MODBUSLOG_ERROR("Failed to init Format Helper!");
		return false;
	}

	m_pLayoutHelper = new ModBusUILayoutHelper(this);
	if (!m_pLayoutHelper)
	{
		MODBUSLOG_ERROR("Failed to create Layout Helper!");
		return false;
	}

	if (!m_pLayoutHelper->onInitialize())
	{
		MODBUSLOG_ERROR("Failed to init Layout Helper!");
		return false;
	}

	m_pDrawHelper = new ModBusUIDrawBackgroundHelper(this);
	stComponentFormat mainFormat = m_pFormatHelper->getMainFormat();
	std::string sBackGroundPath = ModBusResource::getInstance()->getImagePath(mainFormat.mBGUrl);
	this->setFixedSize(mainFormat.mWidth, mainFormat.mHeight);
	if (!m_pDrawHelper->onInitialize(sBackGroundPath))
	{
		MODBUSLOG_ERROR("Failed to init Draw Helper!");
		return false;
	}

	return true;
}

void ModBusButton_Style::onUpdate()
{
	m_pDrawHelper->onUpdate();
}

void ModBusButton_Style::onFinalize()
{
	MOD_FREE_MEMORY(m_pFormatHelper)
	MOD_FREE_MEMORY(m_pLayoutHelper)
}

bool ModBusButton_Style::setStyle()
{
	if (!m_pFormatHelper)
	{
		MODBUSLOG_ERROR("Format Helper pointer is NULL or Invalid!");
		return false;
	}

	m_pFormatHelper->applyCSSFormatToTarget();

	return true;
}

bool ModBusButton_Style::addLayout()
{
	stComponentFormat format = m_pFormatHelper->getMainFormat();
	eLayoutDirection direction = format.mLayoutDirection;

	m_pLayoutHelper->createLayout(direction);

	if (!m_pLayoutHelper->applyLayout(direction, format.mLayoutInsidePadding, format.mLayoutOutsidePadding))
	{
		MODBUSLOG_WARNING("Failed to apply layout!");
		return false;
	}
}

std::string ModBusButton_Style::getStyle()
{
	return m_pFormatHelper->getStyleSheet();
}

bool ModBusButton_Style::getChilds(CSS_MAP& _cssMap)
{
	return true;
}

bool ModBusButton_Style::initChilds()
{
	return true;
}

void ModBusButton_Style::paintEvent(QPaintEvent* event)
{
	m_pDrawHelper->onDraw();
}
