#pragma once
#include <Model/Interface/ModBusItemModel.h>

class ModBusTableModel : public ModBusItemModel
{
public:
    ModBusTableModel();
    virtual ~ModBusTableModel() = default;

public:
    virtual bool onInitialize() override;
    virtual void onFinalize() override;
    virtual void onUpdate() override;

    virtual bool setData(const std::string&, const int&) override;
    virtual QVariant getData(const std::string&, const int&) override;
    virtual bool addItem(IModBusItem*) override;
    virtual bool removeItem(const int&) override;
    virtual void clearModelItem() override;
};
