#pragma once
#include<Core/pch.h>
#include<Helper/Interface/ModBusUIHelper.h>

enum eLayoutDirection;
class MOD_API ModBusLayout
{
public:

	ModBusLayout(const std::string& _id = "", const eLayoutDirection& _direction = eLayoutDirection::Horizontal);
	~ModBusLayout() = default;

	bool onInit(const std::string&);	// Init for parent layout (Contain other child layout)
	bool onInit(WidgetBase*);			// Init for single layout wrap around only one custom widget
	void finalize();

	std::string mId;
	eLayoutDirection mDirection;
	std::list<std::string> mChildIds;
	double* mMargin;
	double* mContentMargin;
	double mGap;
};

class MOD_API ModBusUILayoutHelper : public ModBusUIHelper
{
public:
	ModBusUILayoutHelper(QWidget* _target=nullptr, WidgetBase* _ref = nullptr);
	virtual ~ModBusUILayoutHelper() = default;

	virtual bool onInitialize(const std::string& _path="") override;
	virtual bool onInitialize(const CSS_MAP&);
	virtual void onFinalize() override;
	virtual void onUpdate() override;

public:
	bool parseCSSRuleToLayout(const CSS_MAP&);
	bool createLayout();
	QLayout* getLayout(const std::string&);
	bool applyLayout(const eLayoutDirection&, const double&, double*);
	void addComponentToLayout(const eLayoutDirection&, QWidget*&);

protected:
	QLayout* m_pVerticalLayout;
	QLayout* m_pHorizontalLayout;
	QLayout* m_pGridLayout;
	std::list<QLayout*> m_layouts;
	std::list<ModBusLayout*> m_layoutInfos;
};
