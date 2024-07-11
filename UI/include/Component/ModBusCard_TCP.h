#pragma once
#include<Component/Interface/ModBusCard.h>

class MOD_API ModBusCard_TCP : public ModBusCard
{
public:
    ModBusCard_TCP(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());
	virtual ~ModBusCard_TCP() = default;

    virtual bool onInitialize() override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;

public:
    virtual bool setStyle() override;
    std::string getStyle();
};
