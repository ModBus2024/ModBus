#include <APIs/Data/ModBusSceneData.h>
#include <Common/ModBusLoggerDef.h>

void ModBusUIData::setData(const int &_dataId, const QVariant &_value)
{
    ecDID did = static_cast<ecDID>(_dataId);
    if(did <= m_startDID || did >= m_endDID)
    {
        MODBUSLOG_ERROR ("Component: %d - Failed to set data! DataId is out of range!", static_cast<int>(m_parentId));
        return;
    }

    if((m_setDataFuncMap.find(did) != m_setDataFuncMap.end()) && (m_setDataFuncMap[did] != nullptr))
    {
        m_setDataFuncMap[did](_value);
    }
}

QVariant ModBusUIData::getData(const int& _dataId, const int& _dataSubId)
{
    // Currently, do not use _dataSubId
    Q_UNUSED(_dataSubId);

    ecDID did = static_cast<ecDID>(_dataId);
    if(did <= m_startDID || did >= m_endDID)
    {
        MODBUSLOG_ERROR ("Component: %d - Failed to set data! DataId is out of range!", static_cast<int>(m_parentId));
        return QVariant();
    }

    if((m_setDataFuncMap.find(did) != m_setDataFuncMap.end()) && (m_setDataFuncMap[did] != nullptr))
    {
        return m_getDataFuncMap[did]();
    }
}
