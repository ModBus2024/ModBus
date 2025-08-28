#pragma once
#include<Model/Data/Interface/IModBusItemData.h>

class ModBusMainMenuItemData : public IModBusItemData
{
private:
    std::string m_menuTitle;
    int m_sceneId;
    bool m_bIsCurrent;
};
