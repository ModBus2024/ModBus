#pragma once
#include <Model/Interface/ModBusItemModel.h>

class ModBusListModel : public QAbstractListModel, public ModBusItemModel
{
    Q_OBJECT
public:
    ModBusListModel()
        : QAbstractListModel{nullptr},
        ModBusItemModel{""}
    {

    }
    virtual ~ModBusListModel() = default;

// public:
//     //Overide Qt Framework
//     virtual QVariant data(const QModelIndex&, int) const override;
//     virtual bool setData(const QModelIndex&, const QVariant&, int) override;
//     virtual int rowCount(const QModelIndex&) const override;
//     virtual QHash<int, QByteArray> roleNames() const override;

//     //Override ModBusItemModel
//     virtual bool onInitialize() override;
//     virtual void onFinalize() override;
//     virtual void onUpdate() override;

//     virtual bool setData(const std::string&, const int&) override;
//     virtual QVariant getData(const std::string&, const int&) override;
//     virtual bool addItem(IModBusItem*) override;
//     virtual bool removeItem(const int&) override;
//     virtual void clearModelItem() override;
};
