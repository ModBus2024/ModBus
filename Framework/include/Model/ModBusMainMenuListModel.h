#pragma once
#include <Model/ModBusListModel.h>

class ModBusMainMenuListModel : public ModBusListModel
{
public:
    ModBusMainMenuListModel();
    ~ModBusMainMenuListModel() = default;

public:
    //Overide Qt Framework
    QVariant data(const QModelIndex&, int) const override;
    bool setData(const QModelIndex&, const QVariant&, int) override;
    int rowCount(const QModelIndex&) const override;
    QHash<int, QByteArray> roleNames() const override;
    QVariant headerData(int, Qt::Orientation, int) const override;
    Qt::ItemFlags flags(const QModelIndex&) const override;
    bool moveRows(const QModelIndex&, int, int, const QModelIndex&, int) override;
    QMap<int, QVariant> itemData(const QModelIndex&) const override;

    //Override ModBusItemModel
    bool onInitialize() override;
    void onFinalize() override;
    void onUpdate() override;

    bool setData(const std::string&, const int&) override;
    QVariant getData(const std::string&, const int&) override;
    bool addItem(IModBusItem*) override;
    bool removeItem(const int&) override;
    void clearModelItem() override;
protected:
    void currentChanged(const QModelIndex&, const QModelIndex&) override;
};
