#pragma once
#include<Core/pch.h>
#include<Helper/ModBusUIHelper.h>

class MOD_API ModBusUIDrawIconHelper : public ModBusUIHelper
{
public:
	ModBusUIDrawIconHelper(QWidget* parent = nullptr);
	virtual ~ModBusUIDrawIconHelper() = default;

	virtual bool onInitialize() override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

protected:
	bool loadIcons(QPixmap*& _pIcon, const char*);
	void paintEvent(QPaintEvent* event) override;

private:
	QPen* m_pPen;
	QPixmap* m_pIcon;
	QRect* m_pTarget;
};