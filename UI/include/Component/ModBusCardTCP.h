#pragma once
#include<Component/ModBusCommonShape.h>

class ModBusUIDrawIconHelper;
class MOD_API ModBusCardTCP : public ModBusCommonShape
{
public:
    ModBusCardTCP(QWidget* parent = nullptr);
	virtual ~ModBusCardTCP() = default;

    virtual bool onInitialize() override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    ModBusUIDrawIconHelper* m_pDrawIconHelper;
};