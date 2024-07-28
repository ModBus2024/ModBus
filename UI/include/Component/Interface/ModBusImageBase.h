#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class ModBusUIDrawHelper;
class MOD_API ModBusImageBase : public QWidget
{
    Q_OBJECT

public:
	ModBusImageBase(QWidget* parent = nullptr, const std::string& _id = "");
	virtual ~ModBusImageBase() = default;

    virtual bool onInitialize(const std::string&) = 0; // The init method of ModBusImage expected a cssRule as input, instead of component name
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;

public:
    virtual stImageFormat getStyle() = 0;

public:
    MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type);

protected:
    std::string m_id;
    ecComponentType m_type{ ecComponentType::TextImage };
    stImageFormat m_mainFormat;
    ModBusUIDrawHelper* m_pDrawHelper;
};