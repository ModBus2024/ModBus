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
	virtual bool initChilds() override;
	virtual bool setStyle() override;
	virtual std::string getStyle() override;
	virtual bool addLayout() override;
	
public:
	MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type) override;

protected:
    void centerComponent(QWidget* _src=nullptr, QWidget* _dst=nullptr) override;
    void keyPressEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

    // Test method
    void onTestButtonClicked();
};
