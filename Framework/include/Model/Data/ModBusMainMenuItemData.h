#pragma once
#include<Model/Data/Interface/IModBusItemData.h>

/**
* ModBusMainMenuItemData
* ----------------
* Data container for ModBusMainMenuItem.
* Stores the raw properties of a main menu entry.
*/
class ModBusMainMenuItemData : public IModBusItemData
{
public:
    ModBusMainMenuItemData() = default;
    virtual ~ModBusMainMenuItemData() = default;

private:
    std::string m_menuTitle;
    int m_sceneId;
    bool m_bIsCurrent;
};
