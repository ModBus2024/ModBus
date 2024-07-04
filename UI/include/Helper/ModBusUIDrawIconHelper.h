#pragma once
#include<Core/pch.h>
#include<Helper/ModBusUIDrawHelper.h>

class MOD_API ModBusUIDrawIconHelper : public ModBusUIDrawHelper
{
public:
	ModBusUIDrawIconHelper(QWidget* parent = nullptr);
	virtual ~ModBusUIDrawIconHelper() = default;

	virtual bool onInitialize(const std::string& _path = "", const ecComponentType& _componentType=ecComponentType::None) override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

	MOD_FORCE_INLINE virtual void setPixMap(QPixmap) override;
	MOD_FORCE_INLINE virtual QPixmap* getPixMap() override;
	MOD_FORCE_INLINE virtual void setTarget(QRect) override;
	MOD_FORCE_INLINE virtual QRect* getTarget() override;

protected:
	void onDraw() override;
	bool loadIcons(QPixmap*& _pIcon, const char*);
	void paintEvent(QPaintEvent* event) override;

private:
	QPen* m_pPen;
	QPixmap* m_pIcon;
	QRect* m_pTarget;
};