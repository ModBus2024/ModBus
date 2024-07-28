#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class ModBusUILayoutHelper;
class ModBusUIFormatHelper;
class MOD_API ModBusButton : public QPushButton
{
    Q_OBJECT

public:
	ModBusButton(QWidget* parent = nullptr, const std::string& _id = "");
	virtual ~ModBusButton() = default;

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

// Override virtual method of Qt Framework
//public:
//    bool eventFilter(QObject* watched, QEvent* event) override;
//
//protected:
//    void mousePressEvent(QMouseEvent* event) override;

protected:
    std::string m_id;
    ecComponentType m_type{ecComponentType::Normal_Button};
    CSS_MAP m_cssMap;
    stComponentFormat m_buttonFormat;
    ModBusUILayoutHelper* m_pLayoutHelper;
    ModBusUIFormatHelper* m_pFormatHelper;
    std::list<std::string> m_componentList;
};