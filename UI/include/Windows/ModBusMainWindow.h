#pragma once
#include<Core/pch.h>
#include<Windows/ModBusWindowBase.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ModBusUIDrawHelper;
class ModBusCardTCP;
class ModBusMainWindow : public ModBusWindowBase
{
public:
    ModBusMainWindow(QWidget *parent = nullptr);
    virtual ~ModBusMainWindow();

    bool onInitialize() override;
    void onUpdate() override;
    void onFinalize() override;
    void onShow() override;

protected:
    void centerWindow();
    void keyPressEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

private:
    ModBusUIDrawHelper* m_pDrawHelper;
    ModBusCardTCP* m_pCard;
};
