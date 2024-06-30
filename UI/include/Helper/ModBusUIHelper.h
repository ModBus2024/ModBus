#pragma once
#include<Core/pch.h>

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

	virtual bool onInitialize() = 0;
	virtual void onFinalize() = 0;
	virtual void onUpdate() = 0;

protected:
	void paintEvent(QPaintEvent* event) override {};
	QWidget* m_parent;
};