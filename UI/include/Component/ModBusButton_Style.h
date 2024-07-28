#pragma once
#include<Component/Interface/ModBusButton.h>

class ModBusUIDrawHelper;
class ModBusMainWindow;
class MOD_API ModBusButton_Style : public ModBusButton
{
public:
    friend class ModBusMainWindow;
	ModBusButton_Style(QWidget* parent = nullptr, const std::string& _id = "");
	virtual ~ModBusButton_Style() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;

public:
    virtual void getComponentList(CSS_MAP&) override;
    virtual bool setStyle() override;
    virtual std::string getStyle() override;
    virtual bool addLayout() override;

protected:
    void paintEvent(QPaintEvent* event) override;

protected:
    ModBusUIDrawHelper* m_pDrawHelper;
};