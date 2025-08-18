#pragma once
#include<APIs/Component/Interface/ModBusComponentBase.h>

class ModBusWindow : public ModBusComponentBase
{
    Q_OBJECT

public:
    ModBusWindow(const ecComponentId& _id, ModBusComponentBase* _parentComponent = nullptr, QObject *parent = nullptr);
    virtual ~ModBusWindow() = default;

    virtual bool onInitialize() override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
};
