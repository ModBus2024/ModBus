#include <Model/ModBusDeviceListModel.h>

ModBusDeviceListModel::ModBusDeviceListModel()
{
    // Nothing to do at this time
}

//Overide Qt Framework
QVariant ModBusDeviceListModel::data(const QModelIndex&, int) const
{
    // Implemented later
    return QVariant();
}

bool ModBusDeviceListModel::setData(const QModelIndex&, const QVariant&, int)
{
    // Implemented later
    return true;
}

int ModBusDeviceListModel::rowCount(const QModelIndex&) const
{
    // Implemented later
    return 0;
}

QHash<int, QByteArray> ModBusDeviceListModel::roleNames() const
{
    // Implemented later
    return QHash<int, QByteArray>();
}

QVariant ModBusDeviceListModel::headerData(int, Qt::Orientation, int) const
{
    // Implemented later
    return QVariant();
}

Qt::ItemFlags ModBusDeviceListModel::flags(const QModelIndex&) const
{
    // Implemented later
    return Qt::NoItemFlags;
}

bool ModBusDeviceListModel::moveRows(const QModelIndex&, int, int, const QModelIndex&, int)
{
    // Implemented later
    return true;
}

QMap<int, QVariant> ModBusDeviceListModel::itemData(const QModelIndex&) const
{
    // Implemented later
    return QMap<int, QVariant>();
}

//Override ModBusItemModel
bool ModBusDeviceListModel::onInitialize()
{
    // Implemented later
    return true;
}

void ModBusDeviceListModel::onFinalize()
{
    // Nothing to do at this time
}

void ModBusDeviceListModel::onUpdate()
{
    // Nothing to do at this time
}

bool ModBusDeviceListModel::setData(const std::string&, const int&)
{
    // Implemented later
    return true;
}

QVariant ModBusDeviceListModel::getData(const std::string&, const int&)
{
    // Implemented later
    return QVariant();
}

bool ModBusDeviceListModel::addItem(IModBusItem*)
{
    // Implemented later
    return true;
}

bool ModBusDeviceListModel::removeItem(const int&)
{
    // Implemented later
    return true;
}

void ModBusDeviceListModel::clearModelItem()
{
    // Nothing to do at this time
}

void ModBusDeviceListModel::currentChanged(const QModelIndex&, const QModelIndex&)
{
    // Nothing to do at this time
}
