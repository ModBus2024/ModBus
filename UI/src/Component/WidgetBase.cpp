#include<Component/Interface/WidgetBase.h>

error_t WidgetBase::getChild(const std::string& _id, WidgetBase*& _child)
{
    if (m_childs.empty())
    {
        MODBUSLOG_INFO("Widget not have any child!");
        return E_OK;
    }
    if (_id.compare("") == 0)
    {
        MODBUSLOG_ERROR("Child's Id is empty or invalid!");
        return E_ERROR;
    }

    for (auto child : m_childs)
    {
        if (child.mId.compare(_id) == 0)
        {
            _child = child.mChild;
            return E_OK;
        }
    }

    return E_ERROR;
}
