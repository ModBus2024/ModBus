#pragma once
#include<Core/pch.h>
#include<Windows/ModBusWindowBase.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ModBusUIDrawHelper;
class MOD_API ModBusMainWindow : public ModBusWindowBase
{
public:
    ModBusMainWindow(QWidget *parent = nullptr, const std::string& _id="");
    virtual ~ModBusMainWindow() = default;

    bool onInitialize() override;
    void onUpdate() override;
    void onFinalize() override;
    void onShow() override;

protected:
    void keyPressEvent(QKeyEvent* event) override;
};
