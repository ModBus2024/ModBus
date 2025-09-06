#include <Model/ModBusTableModel.h>

ModBusTableModel::ModBusTableModel()
    : ModBusItemModel{""}
{
    // Nothing to do at this time
}

//Override ModBusItemModel
bool ModBusTableModel::onInitialize()
{
    // Implemented later
    return true;
}

void ModBusTableModel::onFinalize()
{
    // Nothing to do at this time
}

void ModBusTableModel::onUpdate()
{
    // Nothing to do at this time
}

bool ModBusTableModel::setData(const std::string&, const int&)
{
    // Implemented later
    return true;
}

QVariant ModBusTableModel::getData(const std::string&, const int&)
{
    // Implemented later
    return QVariant();
}

bool ModBusTableModel::addItem(IModBusItem*)
{
    // Implemented later
    return true;
}

bool ModBusTableModel::removeItem(const int&)
{
    // Implemented later
    return true;
}

void ModBusTableModel::clearModelItem()
{
    // Nothing to do at this time
}
