#include<APIs/Component/ModBusWindow.h>

ModBusWindow::ModBusWindow(const ecComponentId& _id, ModBusComponentBase* _parentComponent, QObject *parent)
    : ModBusComponentBase{_id}
{

}

bool ModBusWindow::onInitialize()
{
    return true;
}

void ModBusWindow::onUpdate()
{
    // Nothing to do at this time
}

void ModBusWindow::onFinalize()
{
    // Nothing to do at this time
}
