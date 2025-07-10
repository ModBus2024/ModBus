#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class ModBusUIHelper : public QObject
{
    Q_OBJECT
public:
    explicit ModBusUIHelper(QObject* parent=nullptr)
	{

	}
	virtual ~ModBusUIHelper() = default;

	virtual bool onInitialize(const std::string& _path="") = 0;
	virtual void onFinalize() = 0;
	virtual void onUpdate() = 0;
};
