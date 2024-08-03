#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class ModBusUILayoutHelper;
class ModBusUIDrawHelper;
class ModBusUIFormatHelper;
class MOD_API IWidgetBase
{
public:
    IWidgetBase(const std::string& _id) : m_id(_id) {}
	virtual ~IWidgetBase() = default;

    virtual bool onInitialize(const std::string&) = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

public:
    virtual bool getChilds (CSS_MAP&) = 0;
    virtual bool initChilds() = 0;
    virtual bool setStyle() = 0;
    virtual std::string getStyle() = 0;
    virtual bool addLayout() = 0;

public:
    MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type) = 0;
    MOD_FORCE_INLINE virtual stComponentFormat getFormat() { return m_format; };
    ecComponentType m_type{ecComponentType::MAX};

protected:
    std::string m_id;
    CSS_MAP m_cssMap;
    stComponentFormat m_format;
    ModBusUILayoutHelper* m_pLayoutHelper{ nullptr };
    ModBusUIFormatHelper* m_pFormatHelper{ nullptr };
    ModBusUIDrawHelper* m_pDrawHelper{ nullptr };
    std::list<stChildInfo> m_childs;
};