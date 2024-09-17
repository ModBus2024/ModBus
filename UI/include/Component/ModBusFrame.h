#pragma once
#include<Interface/WidgetBase.h>

class MOD_API ModBusFrame : public QFrame, public WidgetBase
{
    Q_OBJECT

public:
    ModBusFrame(QWidget* parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "", Qt::WindowFlags f = Qt::WindowFlags());
    virtual ~ModBusFrame() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;
};
