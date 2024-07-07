#pragma once
#include<Core/pch.h>
#include<Helper/ModBusUIHelper.h>

enum eLayoutDirection;
class MOD_API ModBusUILayoutHelper : public ModBusUIHelper
{
public:
	ModBusUILayoutHelper(QWidget* _target=nullptr);
	virtual ~ModBusUILayoutHelper() = default;

	virtual bool onInitialize(const std::string& _path="", const ecComponentType& _componentType=ecComponentType::None) override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

public:
	bool createLayout(const eLayoutDirection&);
	QLayout* getLayout(const eLayoutDirection&);
	void applyLayout(const eLayoutDirection&, const int&, int*);
	void addComponentToLayout(const eLayoutDirection&, QWidget*&);

protected:
	QLayout* m_pVerticalLayout;
	QLayout* m_pHorizontalLayout;
	QLayout* m_pGridLayout;
};
