#pragma once
#include<Core/pch.h>
#include<Windows/ModBusWindowBase.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ModBusUIDrawHelper;
class ModBusCard_TCP;
class ModBusButton_Style;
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
    void centerComponent(QWidget* _src=nullptr, QWidget* _dst=nullptr) override;
    void keyPressEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    void addLayout();

    // Test method
    void onTestButtonClicked();

private:
    bool loadComponentList();

private:
    ModBusUIDrawHelper* m_pDrawHelper;
    ModBusCard_TCP* m_pCard;
    ModBusButton_Style* styledButton;
    std::list<QWidget*> m_componentList;
};
