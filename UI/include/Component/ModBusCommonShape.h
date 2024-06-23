#pragma once
#include<Core/pch.h>

class ModBusDrawHelper;
class ModBusLayoutHelper;
class ModBusCommonShape : public QWidget
{
	Q_OBJECT
public:
    explicit ModBusCommonShape(QWidget* parent = nullptr) : QWidget(parent) {}
	virtual ~ModBusCommonShape() = default;

    virtual bool onInitialize() = 0;
    virtual void Finalize() = 0;
    virtual void update() = 0;

protected:
    ModBusDrawHelper* m_pDrawHelper;
    ModBusLayoutHelper* m_pLayoutHelper;
};
