#pragma once
#include<Core/pch.h>

class ModBusUIDrawHelper;
//class ModBusUILayoutHelper;
class ModBusUIFormatHelper;
class ModBusCommonShape : public QWidget
{
	Q_OBJECT

public:
    ModBusCommonShape(QWidget* parent = nullptr);
	virtual ~ModBusCommonShape() = default;

    virtual bool onInitialize() = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

protected:
    ModBusUIDrawHelper* m_pDrawHelper;
    ModBusUIFormatHelper* m_pFormatHelper;
    //ModBusUILayoutHelper* m_pLayoutHelper;
};
