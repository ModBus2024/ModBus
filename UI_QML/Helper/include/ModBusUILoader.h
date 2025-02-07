#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class ModBusUIHelper;
class MOD_API ModBusUILoader : public QObject
{
    Q_OBJECT
public:
    virtual ~ModBusUILoader() = default;
    static ModBusUILoader* getInstance();

    virtual bool onInitialize(const std::string& _path="");
    virtual void onFinalize();
    virtual void onUpdate();

    // Load all component's property
    bool loadProperties(const std::string&);
    ModBusUIHelper* getHelper();

private:
    static ModBusUILoader* m_pInstance;
    explicit ModBusUILoader(QObject* parent=nullptr);
    ModBusUIHelper* m_pFormatHelper;
};
