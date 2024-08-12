#pragma once
#include<Component/Interface/ModBusCard.h>

struct stCardFormat;
class MOD_API ModBusCard_TCP : public ModBusCard
{
public:
    ModBusCard_TCP(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags(), const std::string& _id="");
	virtual ~ModBusCard_TCP() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;

public:
    bool makeChildList(CSS_MAP&) override;
    bool initChilds() override;
    bool setStyle() override;
    std::string getStyle() override;
    bool addLayout() override;
};
