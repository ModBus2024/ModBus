#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

/**
 * IModBusItemData
 * ----------------
 * Base class for data objects associated with Modbus items.
 * Inherits from QObject to integrate with Qt’s meta-object system.
 *
 * Role in hierarchy:
 *   - Provides the data layer for IModBusItem implementations.
 *   - Can be extended to represent different Modbus entities (coil, register,
 *     device parameter, etc.).
 *
 * Responsibilities:
 *   - Encapsulate the raw data or value of a Modbus item.
 *   - Potentially emit signals when data changes, allowing models/views to react.
 *
 * Design notes:
 *   - Currently defined as an interface placeholder.
 *   - Concrete subclasses should provide members for actual data storage
 *     and transformation logic.
 *
 * Usage:
 *   - Derive from this class to implement Modbus item-specific data types.
 *   - Instances are typically owned by Modbus items (IModBusItem).
 */
class IModBusItemData : public QObject
{
    Q_OBJECT
public:
    IModBusItemData() = default;

    virtual ~IModBusItemData() = default;
};
