#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<Model/Item/Interface/IModBusItem.h>

using RoleInfoMap = std::map<std::string, int>;

enum class ecModBusModelType;
class ModBusItemModel
{
public:
    ModBusItemModel(const std::string&)
    {

    }

    virtual ~ModBusItemModel() = default;

public:
    virtual bool onInitialize() = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

    virtual bool setData(const std::string&, const int&) = 0;
    virtual QVariant getData(const std::string&, const int&) = 0;
    virtual bool addItem(IModBusItem*) = 0;
    virtual bool removeItem(const int&) = 0;
    virtual void clearModelItem() = 0;

protected:
    virtual void currentChanged(const QModelIndex&, const QModelIndex&) = 0;

protected:
    std::string m_id;
    int m_currentRow;
    int m_currentColumn;
    ecModBusModelType m_type;
    RoleInfoMap m_roleMap;
    QList<IModBusItem*> m_items;
};
