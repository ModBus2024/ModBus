#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<Model/Data/Interface/IModBusItemData.h>

class IModBusItem
{
public:
    virtual bool onInitialize() = 0;
    virtual void onFinalize() = 0;

    virtual bool setData(const int&, const QVariant&) = 0;
    virtual QVariant getData(const int&) = 0;

private:
    IModBusItemData* m_data {nullptr};
};
