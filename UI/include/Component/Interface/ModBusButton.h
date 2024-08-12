#pragma once
#include<Component/Interface/WidgetBase.h>

class MOD_API ModBusButton : public QPushButton, public WidgetBase
{
    Q_OBJECT

public:
	ModBusButton(QWidget* parent = nullptr, const std::string& _id = "");
	virtual ~ModBusButton() = default;

    virtual bool onInitialize(const std::string&) = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

public:
    virtual bool makeChildList(CSS_MAP&) = 0;
    virtual bool initChilds() = 0;
    virtual bool setStyle() = 0;
    virtual std::string getStyle() = 0;
    virtual bool addLayout() = 0;

public:
    MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type) override;

// Override virtual method of Qt Framework
//public:
//    bool eventFilter(QObject* watched, QEvent* event) override;
//
//protected:
//    void mousePressEvent(QMouseEvent* event) override;
};