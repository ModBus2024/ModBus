#pragma once
#include<Helper/ModBusUIHelper.h>

class ModBusUIDrawHelper : public ModBusUIHelper
{
public:
	ModBusUIDrawHelper(QWidget* parent = nullptr);
	virtual ~ModBusUIDrawHelper() = default;

	virtual bool onInitialize(const std::string& _path = "", const ecComponentType& _componentType=ecComponentType::None) = 0;
	virtual void onFinalize() = 0;
	virtual void onUpdate() = 0;

	MOD_FORCE_INLINE virtual void setPixMap(QPixmap) = 0;
	MOD_FORCE_INLINE virtual QPixmap* getPixMap() = 0;
	MOD_FORCE_INLINE virtual void setTarget(QRect) = 0;
	MOD_FORCE_INLINE virtual QRect* getTarget() = 0;

protected:
	virtual void onDraw() = 0;

private:
	QPen* m_pPen;
	QRect* m_pTarget;
};