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

	virtual void setPixMap(QPixmap _pixMap);
	virtual QPixmap*& getPixMap();
	virtual void setTarget(QRectF _target);
	virtual QRectF*& getTarget();

protected:
	void paintEvent(QPaintEvent* event) override;

private:
	QPen* m_pPen;
	QPainter* m_pPainter;
	QPixmap* m_pBackground;
	QRectF* m_pTarget;
};