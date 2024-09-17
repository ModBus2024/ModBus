#include<Interface/WidgetBase.h>
#include<Helper/ModBusUIFormatHelper.h>
#include<Factory/ModBusCreator.h>
#include<Windows/ModBusMainWindow.h>
#include<Component/ModBusButton.h>
#include<Component/ModBusFrame.h>
#include<Component/ModBusImage.h>
#include<Common/ModBusEnumDeclare.h>

bool WidgetBase::makeChildList(CSS_MAP& _cssMap)
{
    if (_cssMap.empty())
    {
        MODBUSLOG_ERROR("CSS Map is empty!");
        return false;
    }

    for (auto pair : _cssMap)
    {
        if (pair.first.compare(".main") == 0)
        {
            continue;
        }

        WidgetBase* child = nullptr;
        std::string sPivotStr = "type: ";
        int nFirstTypeIdx = pair.second.find(sPivotStr);
        if (nFirstTypeIdx == std::string::npos)
        {
            MODBUSLOG_ERROR("CSS format missing 'Type' property!");
            return false;
        }

        // Get 2 more characters behind "type: "
        std::string sCheckType = pair.second.substr(nFirstTypeIdx, sPivotStr.length() + 2);

        if (sCheckType.compare("type: Fr") == 0)
        {
            child = g_ModBusCreator->createComponent(ecComponentType::Frame, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("type: Bu") == 0)
        {
            child = g_ModBusCreator->createComponent(ecComponentType::Button, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        // vuchu: Currently, Image and Label widget are cheated as the same
        else if (sCheckType.compare("type: Im") == 0 || sCheckType.compare("type: La") == 0)
        {
            child = g_ModBusCreator->createComponent(ecComponentType::Image, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        //else if (sCheckType.compare("type: La") == 0)
        //{
        //    MODBUSLOG_INFO("Label widget is not supported yet!");
        //}
        else if (sCheckType.compare("type: Te") == 0)
        {
            MODBUSLOG_INFO("TextField widget is not supported yet!");
        }
        else
        {
            MODBUSLOG_WARNING("Style is missing type property!");
            return false;
        }

        if (child)
        {
            m_childs.emplace_back(child);
        }
    }

    return true;
}

bool WidgetBase::initChilds()
{
    bool bRtn = true;
    if (m_childs.empty())
    {
        MODBUSLOG_INFO("%s: %s dose not have any child!", ModBusEnumDeclare::getInstance()->convertToComponentTypeString(m_type).c_str(), m_id.c_str());
    }
    else
    {
        for (auto pChild : m_childs)
        {
            CSS_MAP childMap = m_pFormatHelper->getCSSMap();
            std::string sCSSStyle = childMap[std::string(".").append(pChild->m_id)];
            if (!pChild->onInitialize(sCSSStyle))
            {
                MODBUSLOG_ERROR("Failed to init component: %s", pChild->m_id);
                bRtn = false;
                break;
            }
        }
    }

    return bRtn;
}

MOD_ERROR WidgetBase::getFormat(stComponentFormat& _format)
{
    MOD_ERROR error = E_OK;
    if (m_pFormatHelper)
    {
        _format = m_pFormatHelper->getMainFormat();
    }
    else
    {
        MODBUSLOG_ERROR("Format helper is null! Get format failed!");
        error = E_ERROR;
    }
    return error;
}

WidgetBase* WidgetBase::getChild(const std::string& _id)
{
    WidgetBase* pChild = nullptr;
    if (m_childs.empty())
    {
        MODBUSLOG_INFO("Widget not have any child!");
    }
    else if (_id.compare("") == 0)
    {
        MODBUSLOG_ERROR("Child's Id is empty or invalid!");
    }
    else
    {
        for (auto child : m_childs)
        {
            if (child->getId().compare(_id) == 0)
            {
                pChild = child;
            }
        }
    }

    if (!pChild)
    {
        MODBUSLOG_WARNING("There is no child with id: %s in %s 's child list!", _id.c_str(), m_id.c_str());
    }

    return pChild;
}

QWidget* WidgetBase::toWidgetInterface()
{
    QWidget* ref = nullptr;
    switch (m_type)
    {
    case ecComponentType::Button:
        ref = dynamic_cast<ModBusButton*>(this);
        break;
    case ecComponentType::Label:
        MODBUSLOG_INFO("Label type is not supported yet!");
        break;
    case ecComponentType::TextField:
        MODBUSLOG_INFO("TextField type is not supported yet!");
        break;
    case ecComponentType::Frame:
        ref = dynamic_cast<ModBusFrame*>(this);
        break;
    case ecComponentType::Window:
        ref = dynamic_cast<ModBusMainWindow*>(this);
        break;
    case ecComponentType::Image:
        ref = dynamic_cast<ModBusImage*>(this);
        break;
    default:
        MODBUSLOG_WARNING("Widget's type is invalid!");
        break;
    }

    return ref;
}

WidgetBase* WidgetBase::toWidgetBaseInterface(QWidget* _srcObj, const ecComponentType& _type)
{
    WidgetBase* ref = nullptr;
    switch (_type)
    {
    case ecComponentType::Button:
        ref = dynamic_cast<ModBusButton*>(_srcObj);
        break;
    case ecComponentType::Label:
        MODBUSLOG_INFO("Label type is not supported yet!");
        break;
    case ecComponentType::TextField:
        MODBUSLOG_INFO("TextField type is not supported yet!");
        break;
    case ecComponentType::Frame:
        ref = dynamic_cast<ModBusFrame*>(_srcObj);
        break;
    case ecComponentType::Window:
        MODBUSLOG_INFO("Window type is not supported yet!");
        break;
    case ecComponentType::Image:
        ref = dynamic_cast<ModBusImage*>(_srcObj);
        break;
    default:
        MODBUSLOG_WARNING("Widget's type is invalid!");
        break;
    }

    return ref;
}

void WidgetBase::centerComponent(QWidget* _dst)
{
    if (_dst == toWidgetInterface())
    {
        MOD_ASSERT("Source Widget and Dest Widget are the same!");
    }

    QRect screenGeometry = (_dst == nullptr) ? QApplication::primaryScreen()->geometry() : _dst->geometry();

    int x = (screenGeometry.width() - toWidgetInterface()->width()) / 2;
    int y = (screenGeometry.height() - toWidgetInterface()->height()) / 2;
    toWidgetInterface()->move(x, y);
}

void WidgetBase::setType(const ecComponentType& _type)
{
    if (ecComponentType::None == _type || ecComponentType::MAX == _type)
    {
        MODBUSLOG_WARNING("New type is invalid!");
    }
    else
    {
        m_type = _type;
    }
}

bool WidgetBase::applyLayout()
{
    if (!m_pFormatHelper)
    {
        MODBUSLOG_ERROR("Format helper is NULL!");
        return false;
    }

    stComponentFormat mainFormat = m_pFormatHelper->getMainFormat();
    toWidgetInterface()->move(mainFormat.mMoveX, mainFormat.mMoveY);
}
