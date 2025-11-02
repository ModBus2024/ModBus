#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>
#include<Model/Item/Interface/IModBusItem.h>

using RoleInfoMap = std::map<std::string, int>;

enum class ecModBusModelType;
/**
 * ModBusItemModel
 * ----------------
 * Abstract base class for Modbus-specific data models, analogous to Qt’s
 * QAbstractItemModel but customized for Modbus applications.
 *
 * Role in hierarchy:
 *   - Serves as the foundation for specialized models such as
 *     ModBusAddressModel and ModBusDeviceModel.
 *   - Defines the common interface for all Modbus models, ensuring consistent
 *     initialization, update cycles, and item management.
 *
 * Responsibilities:
 *   - Lifecycle: initialization, finalization, and periodic updates.
 *   - Data access: set and get data based on item identifier and role.
 *   - Item management: add, remove, clear Modbus items.
 *   - Current index tracking via currentChanged().
 *
 * Design notes:
 *   - Uses a role map (RoleInfoMap) to provide flexible role-based data
 *     access (similar to Qt’s roles in item models).
 *   - Holds and manages Modbus items (IModBusItem*) in an internal list.
 *   - Identified by a model ID string and typed with ecModBusModelType.
 *
 * Usage:
 *   - Subclass this interface to implement concrete models.
 *   - Integrate with Qt views or custom application logic for Modbus data.
 */
class ModBusItemModel
{
public:
    ModBusItemModel(const std::string& _id = "") : m_id(_id)
    {

    }

    virtual ~ModBusItemModel() = default;

public:
    // Initialize the model before use (allocate resources, prepare state). Returns true if successful.
    virtual bool onInitialize() = 0;

    // Finalize the model (release resources, clean shutdown).
    virtual void onFinalize() = 0;

    // Update the model state, e.g., refresh values from the Modbus backend.
    virtual void onUpdate() = 0;

    // Set data in a model item for a given role. Returns true if successful.
    virtual bool setData(const std::string&, const int&) = 0;

    // Get data from a model item for a given role. Returns a QVariant containing the value.
    virtual QVariant getData(const std::string&, const int&) = 0;

    // Add a new Modbus item to the model. Returns true if added successfully.
    virtual bool addItem(IModBusItem*) = 0;

    // Remove a Modbus item by its row index. Returns true if removed successfully.
    virtual bool removeItem(const int&) = 0;

    // Clear all items managed by the model.
    virtual void clearModelItem() = 0;

protected:
    // React to changes in the current selection index (row/column).
    virtual void currentChanged(const QModelIndex&, const QModelIndex&) = 0;

protected:
    std::string m_id {""};
    int m_currentRow {0};
    int m_currentColumn {0};
    ecModBusModelType m_type {ecModBusModelType::None};
    RoleInfoMap m_roleMap {};
    QList<IModBusItem*> m_items;
};
