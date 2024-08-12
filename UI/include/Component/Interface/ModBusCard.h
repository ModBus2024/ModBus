#pragma once
#include<Component/Interface/WidgetBase.h>

class MOD_API ModBusCard : public QFrame, public WidgetBase
{
    Q_OBJECT

public:
    ModBusCard(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags(), const std::string& _id = "");
    virtual ~ModBusCard() = default;

    virtual bool onInitialize(const std::string&) = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

public:
    virtual bool makeChildList (CSS_MAP&) = 0;
    virtual bool initChilds() = 0;
    virtual bool setStyle() = 0;
    virtual std::string getStyle() = 0;
    virtual bool addLayout() = 0;

public:
    MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type) override;
};
