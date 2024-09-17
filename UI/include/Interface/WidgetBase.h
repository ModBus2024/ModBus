#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusLoggerDef.h>

class ModBusUIFormatHelper;
class MOD_API WidgetBase
{
public:
    WidgetBase(WidgetBase* _ref=nullptr, const std::string& _id="") : m_id(_id), m_parent(_ref) {}
	virtual ~WidgetBase() = default;

    virtual bool onInitialize(const std::string&) = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

public:
    virtual bool applyLayout();
    virtual void setType(const ecComponentType& _type);
    MOD_FORCE_INLINE virtual ecComponentType getType() { return m_type; }
    MOD_FORCE_INLINE virtual std::string getId() { return m_id; }
    MOD_FORCE_INLINE virtual std::list<WidgetBase*> getChildList() { return m_childs; }
    virtual MOD_ERROR getFormat(stComponentFormat&);
    virtual WidgetBase* getChild(const std::string&);
    virtual void centerComponent(QWidget* _dst=nullptr);

    // Convert WidgetBase to QWidget
    QWidget* toWidgetInterface();
    static WidgetBase* toWidgetBaseInterface(QWidget*, const ecComponentType&);

protected:
    virtual bool makeChildList (CSS_MAP&);
    virtual bool initChilds();

protected:
    std::string m_id;
    ecComponentType m_type{ecComponentType::MAX};
    ModBusUIFormatHelper* m_pFormatHelper{ nullptr };
    WidgetBase* m_parent{ nullptr };
    std::list<WidgetBase*> m_childs;
};