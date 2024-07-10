#pragma once
#include<Component/Interface/ModBusComponentBase.h>

class MOD_API ModBusCard : public ModBusComponentBase
{
public:
    ModBusCard(QWidget* parent = nullptr);
	virtual ~ModBusCard() = default;

    //virtual bool loadFormat() = 0;
    virtual bool setStyle() = 0;
};