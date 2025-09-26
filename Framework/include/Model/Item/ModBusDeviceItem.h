#pragma once
#include<Model/Item/Interface/IModBusItem.h>
#include<Model/Data/ModBusDeviceItemData.h>

class ModBusDeviceItem : public IModBusItem
{
public:
    ModBusDeviceItem() = default;
    virtual ~ModBusDeviceItem() = default;

    bool onInitialize() override;
    void onFinalize() override;

    bool setData(const int&, const QVariant&) override;
    QVariant getData(const int&) override;

private:
    ModBusDeviceItemData* m_itemData {nullptr};
};
