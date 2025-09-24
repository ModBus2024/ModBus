#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<Model/Data/Interface/IModBusItemData.h>

/**
* IModBusItem
* ----------------
* Abstract interface for all Modbus items.
*
* Responsibilities:
*   - Define API for data setting/getting via roles.
*   - Define lifecycle hooks (initialize/finalize).
*   - Own a pointer to an IModBusItemData structure.
*/
class IModBusItem
{
public:
    IModBusItem() = default;
    virtual ~IModBusItem() = default;

    virtual bool onInitialize() = 0;
    virtual void onFinalize() = 0;

    virtual bool setData(const int&, const QVariant&) = 0;
    virtual QVariant getData(const int&) = 0;

private:
    IModBusItemData* m_data {nullptr};
};
