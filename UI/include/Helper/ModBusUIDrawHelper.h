#pragma once
#include<Helper/ModBusUIHelper.h>

class ModBusUIDrawHelper : public ModBusUIHelper
{
public:
	ModBusUIDrawHelper(QWidget* parent = nullptr);
	virtual ~ModBusUIDrawHelper() = default;

	virtual bool onInitialize() override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

	MOD_FORCE_INLINE virtual void setPixMap(QPixmap _pixMap);
	MOD_FORCE_INLINE virtual QPixmap* getPixMap();
	MOD_FORCE_INLINE virtual void setTarget(QRect _target);
	MOD_FORCE_INLINE virtual QRect* getTarget();

protected:
	bool loadBackground(const char*);
	void paintEvent(QPaintEvent* event) override;

private:
	QPen* m_pPen;
	QPixmap* m_pBackground;
	QRect* m_pTarget;
};