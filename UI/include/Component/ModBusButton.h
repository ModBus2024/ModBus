#pragma once
#include<Interface/WidgetBase.h>

class MOD_API ModBusButton : public QPushButton, public WidgetBase
{
    Q_OBJECT

public:
	ModBusButton(QWidget* parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
	virtual ~ModBusButton() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;

// Override virtual method of Qt Framework
//public:
//    bool eventFilter(QObject* watched, QEvent* event) override;
//
//protected:
//    void mousePressEvent(QMouseEvent* event) override;
};