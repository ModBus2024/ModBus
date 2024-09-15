#pragma once
#include<Interface/WidgetBase.h>

class MOD_API ModBusImage : public QWidget, public WidgetBase
{
    Q_OBJECT

public:
	ModBusImage(QWidget* parent = nullptr, const std::string& _id = "");
	virtual ~ModBusImage() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;
};