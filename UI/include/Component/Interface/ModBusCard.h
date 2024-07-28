#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class ModBusUILayoutHelper;
class ModBusUIFormatHelper;

class MOD_API ModBusCard : public QFrame
{
    Q_OBJECT

public:
    ModBusCard(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags(), const std::string& _id = "");
    virtual ~ModBusCard() = default;

    virtual bool onInitialize(const std::string&) = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

public:
    virtual void getComponentList(CSS_MAP&) = 0;
    virtual bool setStyle() = 0;
    virtual std::string getStyle() = 0;
    virtual bool addLayout() = 0;

public:
    MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type);

protected:
    std::string m_id;
    ecComponentType m_type{ ecComponentType::Card };
    ModBusUILayoutHelper* m_pLayoutHelper;
    ModBusUIFormatHelper* m_pFormatHelper;
    std::list<std::string> m_componentList;
};
