#pragma once
#include<Model/Item/Interface/IModBusItem.h>
#include<Model/Data/ModBusMainMenuItemData.h>

/*
 * ModBusMainMenuItem
 * ----------------
 * Represents a single main menu item.
 * Implements IModBusItem and provides item-level data management.
 *
 * Responsibilities:
 *  - Encapsulate a main menu entry (with title, scene id, current state).
 *  - Provide set/get access to its data fields.
 *  - Manage its own lifecycle (initialize/finalize).
 */
class ModBusMainMenuItem : public IModBusItem
{
public:
    bool onInitialize() override;
    void onFinalize() override;

    bool setData(const int&, const QVariant&) override;
    QVariant getData(const int&) override;

private:
    ModBusMainMenuItemData* m_itemData {nullptr};
};
