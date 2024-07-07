#pragma once
#include<Helper/ModBusUIDrawHelper.h>

class ModBusUIDrawBackgroundHelper : public ModBusUIDrawHelper
{
public:
	ModBusUIDrawBackgroundHelper(QWidget* _target = nullptr);
	virtual ~ModBusUIDrawBackgroundHelper() = default;

	virtual bool onInitialize(const std::string& _path = "", const ecComponentType& _componentType=ecComponentType::None) override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

	MOD_FORCE_INLINE virtual void setPixMap(QPixmap) override;
	MOD_FORCE_INLINE virtual QPixmap* getPixMap() override;
	MOD_FORCE_INLINE virtual void setTarget(QRect) override;
	MOD_FORCE_INLINE virtual QRect* getTarget() override;

	void onDraw() override;

protected:
	bool loadBackground(const char*);

private:
	QPen* m_pPen;
	QPixmap* m_pBackground;
	QRect* m_pTargetRect;
};