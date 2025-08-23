#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

using callbackFuncSet = std::function<void(const QVariant&)>;
using callbackFuncGet = std::function<QVariant()>;
class ModBusUIData : public QObject
{
    Q_OBJECT

public:
    ModBusUIData(const ecComponentId& _parentId)
        : m_parentId(_parentId)
    {

    }
    virtual ~ModBusUIData() = default;

    /*
     * This method will be called each time component created and will init its own UIData
     * @param[in] const int& _startDID: Value of starting valid DID used in this UIData (Base on Component)
     * @param[in] const int& _endDID: Value of ending valid DID used in this UIData (Base on Component)
     * @param[out] bool: Return init status
     * If DID passed to access data is out of range [_startDID, _endDID] -> DID will be invalid
    */
    virtual bool onInitialize(const int&, const int&) = 0;
    virtual void onUpdate() = 0;
    virtual void onFinalize() = 0;

    virtual void setData(const int &, const QVariant &);
    virtual QVariant getData(const int&, const int& _dataSubId=DWORD_MAX);

protected:
    ecDID m_startDID;
    ecDID m_endDID;
    ecComponentId m_parentId;

    std::unordered_map<ecDID, callbackFuncSet> m_setDataFuncMap;
    std::unordered_map<ecDID, callbackFuncGet> m_getDataFuncMap;
};
