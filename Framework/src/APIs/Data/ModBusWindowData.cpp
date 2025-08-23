#include<APIs/Data/ModBusWindowData.h>

ModBusWindowData::ModBusWindowData(const ecComponentId& _parentId)
    : ModBusUIData(_parentId)
{
}

bool ModBusWindowData::onInitialize(const int& _startDID, const int& _endDID)
{
    return true;
}

void ModBusWindowData::onUpdate()
{
    // Nothing to do at this time
}

void ModBusWindowData::onFinalize()
{
    // Nothing to do at this time
}
