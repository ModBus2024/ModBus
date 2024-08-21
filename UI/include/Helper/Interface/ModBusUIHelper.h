#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class WidgetBase;
class ModBusUIHelper
{
public:
	explicit ModBusUIHelper(QWidget* _target=nullptr, WidgetBase* _ref=nullptr) : 
		m_target(_target),
		m_ref(_ref)
	{

	}
	virtual ~ModBusUIHelper() = default;

	virtual bool onInitialize(const std::string& _path="") = 0;
	virtual void onFinalize() = 0;
	virtual void onUpdate() = 0;

protected:
	QWidget* m_target;
	WidgetBase* m_ref;
};