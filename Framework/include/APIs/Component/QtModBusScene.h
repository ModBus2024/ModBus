#pragma once
#include<APIs/Component/ModBusScene.h>

class QtModBusScene : public ModBusScene
{
    Q_OBJECT

public:
    QtModBusScene(const ecComponentId& _id, ModBusComponentBase* _parentComponent = nullptr, QObject *parent = nullptr);
    virtual ~QtModBusScene() = default;

    virtual bool onInitialize() override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;

    virtual bool onCreate(const std::string&, const ecComponentId&) override;
    virtual void setData(const int&, const int&, const QVariant&) override;
    virtual QVariant getData(const int&, const int&) override;
};
