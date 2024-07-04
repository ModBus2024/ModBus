#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class ModBusUIHelper : public QWidget
{
	Q_OBJECT	
public:
	explicit ModBusUIHelper(QWidget* parent=nullptr) : 
		QWidget(parent),
		m_parent(parent)
	{

	}
	virtual ~ModBusUIHelper() = default;

	virtual bool onInitialize(const std::string& _path="", const ecComponentType& _componentType=ecComponentType::None) = 0;
	virtual void onFinalize() = 0;
	virtual void onUpdate() = 0;

protected:
	QWidget* m_parent;
};