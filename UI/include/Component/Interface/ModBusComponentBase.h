#pragma once
#include<Core/pch.h>

class ModBusUILayoutHelper;
class ModBusUIFormatHelper;
class MOD_API ModBusComponentBase : public QWidget
{
	Q_OBJECT

public:
    ModBusComponentBase(QWidget* parent = nullptr);
	virtual ~ModBusComponentBase() = default;

    virtual bool onInitialize() = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

protected:
    ModBusUILayoutHelper* m_pLayoutHelper;
    ModBusUIFormatHelper* m_pFormatHelper;
};
