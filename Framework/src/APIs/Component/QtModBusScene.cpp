#include<APIs/Component/QtModBusScene.h>
#include<APIs/Data/ModBusSceneData.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/SharedData.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>

QtModBusScene::QtModBusScene(const ecComponentId& _id, ModBusComponentBase* _parentComponent, QObject *parent)
    : ModBusScene{_id}
{

}

bool QtModBusScene::onInitialize()
{
    // try
    // {
    //     // Dynamic allocate ModBusSceneData
    //     m_pData = new ModBusSceneData();
    //     if (!m_pData->onInitialize())
    //     {
    //         qDebug("Failed to init ModBusSceneData");
    //         return false;
    //     }
    // }
    // catch(const std::exception& _ex)
    // {
    //     qDebug("Failed to allocate ModBusSceneData: %s", _ex.what());
    // }
    return true;
}

void QtModBusScene::onUpdate()
{
    // Nothing to do at this time
}

void QtModBusScene::onFinalize()
{
    // Free ModBusSceneData instance
    MOD_FREE_MEMORY(m_pData)
}

bool QtModBusScene::onCreate(const std::string& _qmlUrl, const ecComponentId& _id)
{
    // Implemented later
    return true;
}

void QtModBusScene::setData(const int& _dataType, const int& _dataId, const QVariant& _value)
{
    m_pData->setData(_dataId, _value);
}

QVariant QtModBusScene::getData(const int& _dataType, const int& _dataId)
{
    // if (!m_pData)
    // {
    //     // Allocate new ModBusSceneData instance if pointer is NULL
    //     qDebug("m_pData Pointer is NULL! Create new ModBusSceneData");
    //     try
    //     {
    //         // Dynamic allocate ModBusSceneData
    //         m_pData = new ModBusSceneData();
    //     }
    //     catch(const std::exception& _ex)
    //     {
    //         qDebug("Failed to allocate ModBusSceneData: %s", _ex.what());
    //     }
    // }

    return m_pData->getData(_dataType, _dataId);
}
