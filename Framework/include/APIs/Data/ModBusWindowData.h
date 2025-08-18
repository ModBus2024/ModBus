#pragma once
#include<APIs/Data/Interface/ModBusUIData.h>

class ModBusWindowData : public ModBusUIData
{
    Q_OBJECT

public:
    ModBusWindowData();
    virtual ~ModBusWindowData() = default;

    virtual bool onInitialize(const int&, const int&) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
};
