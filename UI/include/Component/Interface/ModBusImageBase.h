#pragma once
#include<Component/Interface/IWidgetBase.h>

class MOD_API ModBusImageBase : public QWidget, public IWidgetBase
{
    Q_OBJECT

public:
	ModBusImageBase(QWidget* parent = nullptr, const std::string& _id = "");
	virtual ~ModBusImageBase() = default;

    virtual bool onInitialize(const std::string&) = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

public:
    virtual bool getChilds (CSS_MAP&) = 0;
    virtual bool initChilds() = 0;
    virtual bool setStyle() = 0;
    virtual std::string getStyle() = 0;
    virtual bool addLayout() = 0;

public:
    MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type) override;
};