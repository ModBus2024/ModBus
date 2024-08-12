#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusLoggerDef.h>

class ModBusUILayoutHelper;
class ModBusUIDrawHelper;
class ModBusUIFormatHelper;
class MOD_API WidgetBase
{
public:
    WidgetBase(const std::string& _id) : m_id(_id) {}
	virtual ~WidgetBase() = default;

    virtual bool onInitialize(const std::string&) = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

public:
    virtual bool makeChildList (CSS_MAP&) = 0;
    virtual bool initChilds() = 0;
    virtual bool setStyle() = 0;
    virtual std::string getStyle() = 0;
    virtual bool addLayout() = 0;
    MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type) = 0;

public:
    MOD_FORCE_INLINE virtual stComponentFormat getFormat() { return m_format; };
    MOD_FORCE_INLINE virtual std::string getId() { return m_id; }
    MOD_FORCE_INLINE virtual std::list<stChildInfo> getChildList() { return m_childs; }
    virtual error_t getChild(const std::string&, WidgetBase*&);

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