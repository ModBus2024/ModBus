#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class ModBusUIHelper
{
public:
	explicit ModBusUIHelper(QWidget* _target=nullptr) : 
		m_target(_target)
	{

	}
	virtual ~ModBusUIHelper() = default;

	virtual bool onInitialize(const std::string& _path="", const ecComponentType& _componentType=ecComponentType::None) = 0;
	virtual void onFinalize() = 0;
	virtual void onUpdate() = 0;

protected:
	QWidget* m_target;
};