#include<Helper/ModBusUILayoutHelper.h>
#include<Common/ModBusLoggerDef.h>

ModBusUILayoutHelper::ModBusUILayoutHelper(QWidget* _target) :
	ModBusUIHelper(_target),
	m_pVerticalLayout(nullptr),
	m_pHorizontalLayout(nullptr),
	m_pGridLayout(nullptr)
{

}

bool ModBusUILayoutHelper::onInitialize(const std::string& _path, const ecComponentType& _componentType)
{
	// ModBusUILayoutHelper doesn't need to init anything at this momment
	return true;
}

void ModBusUILayoutHelper::onFinalize()
{
	MOD_FREE_MEMORY(m_pVerticalLayout)
	MOD_FREE_MEMORY(m_pHorizontalLayout)
	MOD_FREE_MEMORY(m_pGridLayout)
}

void ModBusUILayoutHelper::onUpdate()
{
	// Nothing to do at this momment
}

bool ModBusUILayoutHelper::createLayout(const eLayoutDirection& _layoutDirection)
{
	bool bRtn = true;
	switch (_layoutDirection)
	{
	case Horizontal:
		m_pHorizontalLayout = new QHBoxLayout(m_target);
		if (!m_pHorizontalLayout)
		{
			MODBUSLOG_ERROR("Failed to create Horizontal Layout!");
			bRtn = false;
		}
		break;
	case Vertical:
		m_pVerticalLayout = new QVBoxLayout(m_target);
		if (!m_pVerticalLayout)
		{
			MODBUSLOG_ERROR("Failed to create Vertical Layout!");
			bRtn = false;
		}
		break;
	case Grid:
		m_pGridLayout = new QGridLayout(m_target);
		if (!m_pGridLayout)
		{
			MODBUSLOG_ERROR("Failed to create Grid Layout!");
			bRtn = false;
		}
		break;
	default:
		MODBUSLOG_WARNING("Layout Direction is not supported!");
		bRtn = false;
		break;
	}

	return bRtn;
}

QLayout* ModBusUILayoutHelper::getLayout(const eLayoutDirection& _layoutDirection)
{
	switch (_layoutDirection)
	{
	case Horizontal:
		return m_pHorizontalLayout;
	case Vertical:
		return m_pVerticalLayout;
	case Grid:
		return m_pGridLayout;
	default:
		MODBUSLOG_WARNING("Layout Direction is not supported!");
		break;
	}
}

void ModBusUILayoutHelper::applyLayout(const eLayoutDirection& _layoutDirection, const int& _insidePadding, int* _outsidePadding)
{
	switch (_layoutDirection)
	{
	case Horizontal:
		m_pHorizontalLayout->setSpacing(_insidePadding);
		m_pHorizontalLayout->setContentsMargins(_outsidePadding[Top], _outsidePadding[Bottom], _outsidePadding[Left], _outsidePadding[Right]);
		break;
	case Vertical:
		m_pVerticalLayout->setSpacing(_insidePadding);
		m_pVerticalLayout->setContentsMargins(_outsidePadding[Top], _outsidePadding[Bottom], _outsidePadding[Left], _outsidePadding[Right]);
		break;
	case Grid:
		m_pGridLayout->setSpacing(_insidePadding);
		m_pGridLayout->setContentsMargins(_outsidePadding[Top], _outsidePadding[Bottom], _outsidePadding[Left], _outsidePadding[Right]);
		break;
	default:
		MODBUSLOG_WARNING("Layout Direction is not supported!");
		break;
	}
}

void ModBusUILayoutHelper::addComponentToLayout(const eLayoutDirection& _layoutDirection, QWidget*& _component)
{
	if (!_component)
	{
		MODBUSLOG_ERROR("Widget is NULL!");
		return;
	}
	
	switch (_layoutDirection)
	{
	case Horizontal:
		m_pHorizontalLayout->addWidget(_component);
		break;
	case Vertical:
		m_pVerticalLayout->addWidget(_component);
		break;
	case Grid:
		m_pGridLayout->addWidget(_component);
		break;
	default:
		MODBUSLOG_WARNING("Layout Direction is not supported!");
		break;
	}
}
