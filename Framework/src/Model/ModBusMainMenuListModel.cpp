#include <Model/ModBusMainMenuListModel.h>

// ModBusMainMenuListModel::ModBusMainMenuListModel()
// {
//     // Nothing to do at this time
// }

//Overide Qt Framework
QVariant ModBusMainMenuListModel::data(const QModelIndex&, int) const
{
    // Implemented later
    return QVariant();
}

bool ModBusMainMenuListModel::setData(const QModelIndex&, const QVariant&, int)
{
    // Implemented later
    return true;
}

int ModBusMainMenuListModel::rowCount(const QModelIndex&) const
{
    // Implemented later
    return 0;
}

QHash<int, QByteArray> ModBusMainMenuListModel::roleNames() const
{
    // Implemented later
    return QHash<int, QByteArray>();
}

QVariant ModBusMainMenuListModel::headerData(int, Qt::Orientation, int) const
{
    // Implemented later
    return QVariant();
}

Qt::ItemFlags ModBusMainMenuListModel::flags(const QModelIndex&) const
{
    // Implemented later
    return Qt::NoItemFlags;
}

bool ModBusMainMenuListModel::moveRows(const QModelIndex&, int, int, const QModelIndex&, int)
{
    // Implemented later
    return true;
}

QMap<int, QVariant> ModBusMainMenuListModel::itemData(const QModelIndex&) const
{
    // Implemented later
    return QMap<int, QVariant>();
}

//Override ModBusItemModel
bool ModBusMainMenuListModel::onInitialize()
{
    // Implemented later
    return true;
}

void ModBusMainMenuListModel::onFinalize()
{
    // Nothing to do at this time
}

void ModBusMainMenuListModel::onUpdate()
{
    // Nothing to do at this time
}

bool ModBusMainMenuListModel::setData(const std::string&, const int&)
{
    // Implemented later
    return true;
}

QVariant ModBusMainMenuListModel::getData(const std::string&, const int&)
{
    // Implemented later
    return QVariant();
}

bool ModBusMainMenuListModel::addItem(IModBusItem*)
{
    // Implemented later
    return true;
}

bool ModBusMainMenuListModel::removeItem(const int&)
{
    // Implemented later
    return true;
}

void ModBusMainMenuListModel::clearModelItem()
{
    // Nothing to do at this time
}

void ModBusMainMenuListModel::currentChanged(const QModelIndex&, const QModelIndex&)
{
    // Nothing to do at this time
}
