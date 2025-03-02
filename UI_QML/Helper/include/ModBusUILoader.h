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

    virtual bool onInitialize();
    virtual void onFinalize();
    virtual void onUpdate();

    // Get Helper by Type
    ModBusUIHelper* getHelper(const ecHelperType&);

protected:
    bool onHelperInit();

private:
    static ModBusUILoader* m_pInstance;
    explicit ModBusUILoader(QObject* parent=nullptr);

    ModBusUIHelper* m_pFormatHelper;
};
