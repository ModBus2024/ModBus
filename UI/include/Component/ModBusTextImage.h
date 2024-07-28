#pragma once
#include<Core/pch.h>
#include<Component/Interface/ModBusImageBase.h>

class MOD_API ModBusTextImage : public ModBusImageBase
{
public:
	ModBusTextImage(QWidget* parent = nullptr, const std::string& _id = "");
	virtual ~ModBusTextImage() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;

    virtual stImageFormat getStyle() override;
};