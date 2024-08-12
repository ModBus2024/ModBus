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

public:
    virtual bool makeChildList(CSS_MAP&) override { return true; }
    virtual bool initChilds() override { return true; }
    virtual bool setStyle() override { return true; }
    virtual std::string getStyle() override;
    virtual bool addLayout() override { return true; }
};