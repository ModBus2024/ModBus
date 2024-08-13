#include<Helper/ModBusUILayoutHelper.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/SharedData.h>
#include<Component/Interface/WidgetBase.h>

ModBusLayout::ModBusLayout(const std::string& _id, const eLayoutDirection& _direction) :
	mId(_id),
	mDirection(_direction),
	mChildComponent(std::list<WidgetBase*>())
{
	mMargin = (double*)calloc(4, sizeof(double));
	mContentMargin = (double*)calloc(4, sizeof(double));
}

bool ModBusLayout::onInit(const std::string& _cssRule)
{
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStrFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
	COMOD_ALGORITHM_COMMON_STRINGTONUMBER strToNumFunc = ModBusSharedData::getInstance()->getStringtoNumber();
	std::vector<std::string> properties = splitStrFunc(_cssRule, ';');

	for (auto prop : properties)
	{
		std::vector<std::string> tokens = splitStrFunc(prop, ':');
		if (tokens[0].compare("margin") == 0)
		{
			std::vector<std::string> margin = splitStrFunc(tokens[1], ',');
			double* pivot = mMargin;
			for (auto iter : margin)
			{
				*pivot = strToNumFunc(iter);
				pivot++;
			}
		}
		else if (tokens[0].compare("gap") == 0)
		{
			mGap = strToNumFunc(tokens[1]);
		}
		else if (tokens[0].compare("padding") == 0)
		{
			std::vector<std::string> contentMargin = splitStrFunc(tokens[1], ',');
			double* pivot = mContentMargin;
			for (auto iter : contentMargin)
			{
				*pivot = strToNumFunc(iter);
				pivot++;
			}
		}
		else if (tokens[0].compare("flex-direction") == 0)
		{
			if (tokens[1].compare("row") == 0)
			{
				mDirection = Horizontal;
			}
			else if (tokens[1].compare("column") == 0)
			{
				mDirection = Vertical;
			}
			else if (tokens[1].compare("grid") == 0)
			{
				mDirection = Grid;
			}
			else
			{
				MODBUSLOG_WARNING("Direction of layout: %s -- is invalid!", mId.c_str());
				return false;
			}
		}
		else
		{
			MODBUSLOG_WARNING("Rule: %s -- is skipping...!", tokens[0].c_str());
		}
	}

	return true;
}

bool ModBusLayout::onInit(WidgetBase* _component)
{
	mId = _component->getId();

	stComponentFormat stFormat = _component->getFormat();
	mDirection = stFormat.mLayoutDirection;
	mMargin = stFormat.mMargin;
	mContentMargin = stFormat.mContentMargin;

	return true;
}

void ModBusLayout::finalize()
{
	free(mMargin);
	free(mContentMargin);
}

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

	for (auto layout : m_layouts)
	{
		if (layout)
		{
			layout->finalize();
			delete layout;
			layout = nullptr;
		}
	}
}

void ModBusUILayoutHelper::onUpdate()
{
	// Nothing to do at this momment
}

bool ModBusUILayoutHelper::parseCSSRuleToLayout(CSS_MAP _cssMap)
{
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFunc = ModBusSharedData::getInstance()->getSplitStringPtr();
	if (!splitStringFunc)
	{
		MODBUSLOG_WARNING("Cannot get splitString pointer function!");
		return false;
	}

	/* Parse css's rule for each element found in css format file */
	for (auto pair : _cssMap)
	{
		/* Base case: main rule is not a child */
		if (pair.first.compare(".main") == 0)
		{
			MODBUSLOG_INFO("Rule: %s, is not for layout -- Skipping...", pair.first.c_str());
			continue;
		}

		// Collect child layouts
		if (pair.first.find("layout-") != std::string::npos)
		{
			if (pair.first.find(" ") == std::string::npos)
			{
				std::string key = pair.first.substr(1);
				auto iter = std::find_if(m_layouts.begin(), m_layouts.end(), [&key](ModBusLayout* _layout)
				{
					return _layout->mId.compare(key) == 0;
				});
				
				// If layout's Id is not exist in layout list
				if (iter == m_layouts.end())
				{
					ModBusLayout* layout = new ModBusLayout(key);
					if (!layout->onInit(pair.second))
					{
						MODBUSLOG_ERROR("Failed to init layout: %s", key.c_str());
						return false;
					}
				}
			}
			else
			{
				return true;
			}
		}
	}

	return true;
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

bool ModBusUILayoutHelper::applyLayout(const eLayoutDirection& _layoutDirection, const double& _gap, double* _outsidePadding)
{
	bool bRtn = false;

	switch (_layoutDirection)
	{
	case Horizontal:
		if (m_pHorizontalLayout)
		{
			m_pHorizontalLayout->setSpacing(_gap);
			m_pHorizontalLayout->setContentsMargins(_outsidePadding[Left], _outsidePadding[Top], _outsidePadding[Right], _outsidePadding[Bottom]);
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
			m_pVerticalLayout->setSpacing(_gap);
			m_pVerticalLayout->setContentsMargins(_outsidePadding[Left], _outsidePadding[Top], _outsidePadding[Right], _outsidePadding[Bottom]);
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
			m_pGridLayout->setSpacing(_gap);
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
