#pragma once
#include<APIs/Data/Interface/ModBusUIData.h>

class ModBusSceneData : public ModBusUIData
{
    Q_OBJECT

public:
    ModBusSceneData(const ecComponentId&);
    virtual ~ModBusSceneData() = default;

    virtual bool onInitialize(const int&, const int&) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
};
