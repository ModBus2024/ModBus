#pragma once
#include<Component/ModBusCommonShape.h>

class ModBusUIDrawHelper;
class ModBusUIFormatCardHelper;
class MOD_API ModBusCardTCP : public ModBusCommonShape
{
public:
    ModBusCardTCP(QWidget* parent = nullptr);
	virtual ~ModBusCardTCP() = default;

    virtual bool onInitialize() override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;

    void setStyle();

//protected:
//    void paintevent(QPaintEvent* event) override;

private:
    ModBusUIFormatCardHelper* m_pFormatHelper;
    ModBusUIDrawHelper* m_pDrawIconHelper;
};