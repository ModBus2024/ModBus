#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include <Common/ModBusLoggerDef.h>


enum class ecDID;
using callbackFuncSet = std::function<void(const QVariant&)>;
using callbackFuncGet = std::function<QVariant()>;
class ModBusUIData : public QObject
{
    Q_OBJECT

public:
    ModBusUIData()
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

    virtual void setData(const int &_dataId, const QVariant &_value)
    {
        ecDID did = static_cast<ecDID>(_dataId);
        if(did <= m_startDID || did >= m_endDID)
        {
            MODBUSLOG_ERROR ("Failed to set data!");
            return;
        }

        if((m_setDataFuncMap.find(did) != m_setDataFuncMap.end()) && (m_setDataFuncMap[did] != nullptr))
        {
            m_setDataFuncMap[did](_value);
        }
    }

    virtual QVariant getData(const int& _dataType, const int& _dataId)
    {
        ecDID did = static_cast<ecDID>(_dataId);
        if(did <= m_startDID || did >= m_endDID)
        {
            MODBUSLOG_ERROR ("Failed to get data!");
            return QVariant();
        }

        if((m_setDataFuncMap.find(did) != m_setDataFuncMap.end()) && (m_setDataFuncMap[did] != nullptr))
        {
            return m_getDataFuncMap[did]();
        }
    }

protected:
    ecDID m_startDID;
    ecDID m_endDID;

    std::unordered_map<ecDID, callbackFuncSet> m_setDataFuncMap;
    std::unordered_map<ecDID, callbackFuncGet> m_getDataFuncMap;
};
