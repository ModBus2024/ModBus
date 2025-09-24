#pragma once
#include<Model/Data/Interface/IModBusItemData.h>

class ModBusDeviceItemData : public IModBusItemData
{
public:
    ModBusDeviceItemData() = default;
    virtual ~ModBusDeviceItemData() = default;

private:
    std::string m_menuTitle;
    int m_sceneId;
    bool m_bIsCurrent;
};
