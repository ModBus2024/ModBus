#include<APIs/Component/ModBusScene.h>

ModBusScene::ModBusScene(const ecComponentId& _id, ModBusComponentBase* _parentComponent, QObject *parent)
    : ModBusComponentBase{_id}
{

}

bool ModBusScene::onInitialize()
{
    return true;
}

void ModBusScene::onUpdate()
{
    // Nothing to do at this time
}

void ModBusScene::onFinalize()
{
    // Nothing to do at this time
}
