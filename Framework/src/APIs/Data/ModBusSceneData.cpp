#include<APIs/Data/ModBusSceneData.h>

ModBusSceneData::ModBusSceneData(const ecComponentId& _parentId)
    : ModBusUIData(_parentId)
{

}

bool ModBusSceneData::onInitialize(const int& _startDID, const int& _endDID)
{
    return true;
}

void ModBusSceneData::onUpdate()
{
    // Nothing to do at this time
}

void ModBusSceneData::onFinalize()
{
    // Nothing to do at this time
}
