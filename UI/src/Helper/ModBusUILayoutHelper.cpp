#include<Helper/ModBusUILayoutHelper.h>
#include<Common/ModBusLoggerDef.h>

ModBusUILayoutHelper::ModBusUILayoutHelper(QWidget* _target) :
	ModBusUIHelper(_target),
	m_pVerticalLayout(nullptr),
	m_pHorizontalLayout(nullptr),
	m_pGridLayout(nullptr)
{

}

bool ModBusUILayoutHelper::onInitialize(const std::string& _path)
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

bool ModBusUILayoutHelper::applyLayout(const eLayoutDirection& _layoutDirection, const int& _insidePadding, double* _outsidePadding)
{
	bool bRtn = false;

	switch (_layoutDirection)
	{
	case Horizontal:
		if (m_pHorizontalLayout)
		{
			m_pHorizontalLayout->setSpacing(_insidePadding);
			m_pHorizontalLayout->setContentsMargins(_outsidePadding[Top], _outsidePadding[Bottom], _outsidePadding[Left], _outsidePadding[Right]);
			bRtn = true;
		}
		else
		{
			MODBUSLOG_ERROR("Horizontal layout is not set! Cannot apply horizontal layout!");
		}
		break;
	case Vertical:
		if (m_pVerticalLayout)
		{
			m_pVerticalLayout->setSpacing(_insidePadding);
			m_pVerticalLayout->setContentsMargins(_outsidePadding[Top], _outsidePadding[Bottom], _outsidePadding[Left], _outsidePadding[Right]);
			bRtn = true;
		}
		else
		{
			MODBUSLOG_ERROR("Vertical layout is not set! Cannot apply vertical layout!");
		}
		break;
	case Grid:
		if (m_pGridLayout)
		{
			m_pGridLayout->setSpacing(_insidePadding);
			m_pGridLayout->setContentsMargins(_outsidePadding[Top], _outsidePadding[Bottom], _outsidePadding[Left], _outsidePadding[Right]);
			bRtn = true;
		}
		else
		{
			MODBUSLOG_ERROR("Grid layout is not set! Cannot apply grid layout!");
		}
		break;
	default:
		MODBUSLOG_WARNING("Layout Direction is not supported!");
		break;
	}

	return bRtn;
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
