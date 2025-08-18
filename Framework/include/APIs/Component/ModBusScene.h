#pragma once
#include<APIs/Component/Interface/ModBusComponentBase.h>

class ModBusScene : public ModBusComponentBase
{
    Q_OBJECT

public:
    ModBusScene(const ecComponentId& _id, ModBusComponentBase* _parentComponent = nullptr, QObject *parent = nullptr);
    virtual ~ModBusScene() = default;

    virtual bool onInitialize() override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
};
