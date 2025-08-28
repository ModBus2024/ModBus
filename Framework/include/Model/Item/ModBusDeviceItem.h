#pragma once
#include<Model/Item/Interface/IModBusItem.h>

class ModBusDeviceItem : public IModBusItem
{
public:
    bool onInitialize() override;
    void onFinalize() override;

    bool setData(const int&, const QVariant&) override;
    QVariant getData(const int&) override;
};
