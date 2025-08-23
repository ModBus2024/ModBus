#include<APIs/Component/QtModBusWindow.h>
#include<APIs/Data/ModBusSceneData.h>
#include<Common/ModBusLoggerDef.h>
#include<Common/ModBusResource.h>
#include<Common/SharedData.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusEnumDeclare.h>

QtModBusWindow::QtModBusWindow(const ecComponentId& _id, ModBusComponentBase* _parentComponent, QObject *parent)
    : ModBusWindow{_id}
{

}

bool QtModBusWindow::onInitialize()
{
    // try
    // {
    //     // Dynamic allocate ModBusWindowData
    //     m_pData = new ModBusWindowData();
    //     if (!m_pData->onInitialize())
    //     {
    //         qDebug("Failed to init ModBusWindowData");
    //         return false;
    //     }
    // }
    // catch(const std::exception& _ex)
    // {
    //     qDebug("Failed to allocate ModBusWindowData: %s", _ex.what());
    // }
    return true;
}

void QtModBusWindow::onUpdate()
{
    // Nothing to do at this time
}

void QtModBusWindow::onFinalize()
{
    // Free ModBusWindowData instance
    MOD_FREE_MEMORY(m_pData)
}

bool QtModBusWindow::onCreate(const std::string& _qmlUrl, const ecComponentId& _id)
{
    // Implemented later
    return true;
}

void QtModBusWindow::setData(const int& _dataType, const int& _dataId, const QVariant& _value)
{
    m_pData->setData(_dataId, _value);
}

QVariant QtModBusWindow::getData(const int& _dataType, const int& _dataId)
{
    // if (!m_pData)
    // {
    //     // Allocate new ModBusWindowData instance if pointer is NULL
    //     qDebug("m_pData Pointer is NULL! Create new ModBusWindowData");
    //     try
    //     {
    //         // Dynamic allocate ModBusWindowData
    //         m_pData = new ModBusWindowData();
    //     }
    //     catch(const std::exception& _ex)
    //     {
    //         qDebug("Failed to allocate ModBusWindowData: %s", _ex.what());
    //     }
    // }

    return m_pData->getData(_dataType, _dataId);
}
