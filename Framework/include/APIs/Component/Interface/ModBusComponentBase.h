#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<APIs/Data/Interface/ModBusUIData.h>

enum class ecComponentId;
class ModBusUIData;
class ModBusComponentBase : public QObject
{
    Q_OBJECT
    Q_PROPERTY(ModBusUIData* data READ data)
public:
    /*
     * Constructor should be declared with default parameters
     * @param[in] _id: Id of component that present in QML side
     * @param[in] _parentComponent: Parent Component (Just for reference) -> Default is nullptr
     * @param[in] _parent: Parent component -> Default is nullptr
    */
    ModBusComponentBase(const ecComponentId& _id, ModBusComponentBase* _parentComponent = nullptr, QObject *parent = nullptr)
        : QObject(parent),
        m_pParent(_parentComponent),
        m_id(_id)
    {

    }
    ~ModBusComponentBase() = default;

    virtual bool onInitialize() = 0;
    virtual void onUpdate() = 0;
    virtual void onFinalize() = 0;

    /*
     * This method create new QtQuick component base on existed QML template
     * @param[in] _qmlUrl: Url of QML template to load this component onto Screen
     * @param[out] Boolean: Return status that QQuickItem was created successfully or not
    */
    virtual bool onCreate(const std::string&, const ecComponentId&) = 0;

    /*
     * Method setData used to update data that stored in each Component
     * @param[in] const int& _dataType: Type of data Client want to update
     * @param[in] const int& _dataId: ID of data Client want to update
     * @param[in] const QVariant& _value: Value that Client want to update to Component's data
    */
    virtual void setData(const int&, const int&, const QVariant&) = 0;

    /*
     * Method getData used to get data that stored in each Component
     * This method used by Client only (Not belong to Qt Meta-Object System)
     * @param[in] const int& _dataType: Type of data Client want to get
     * @param[in] const int& _dataId: ID of data Client want to get
     * @param[out] QVariant: Return value that need to access in QML side -> Default is QVariant()
    */
    virtual QVariant getData(const int&, const int&) = 0;

    virtual ModBusUIData* data()
    {
        return m_pData;
    }

protected:
    ModBusComponentBase* m_pParent {nullptr};
    ecComponentId m_id;
    ecComponentType m_type;
    ModBusUIData* m_pData {nullptr};
};
