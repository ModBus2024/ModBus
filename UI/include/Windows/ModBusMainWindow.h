#pragma once
#include<Core/pch.h>
#include<Windows/ModBusWindowBase.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ModBusUIDrawHelper;
class ModBusCard_TCP;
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
	virtual void getComponentList(CSS_MAP&) override;
    void centerWindow();
    void keyPressEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

private:
    bool loadComponentList();

private:
    ModBusUIDrawHelper* m_pDrawHelper;
    ModBusCard_TCP* m_pCard;
    std::list<QWidget*> m_componentList;
};
