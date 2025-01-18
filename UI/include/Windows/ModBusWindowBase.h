#pragma once
#include<Core/pch.h>
#include<Common/SharedData.h>
#include<Interface/WidgetBase.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ModBusUIFormatHelper;
class ModBusUILayoutHelper;
class WidgetBase;
class MOD_API ModBusWindowBase : public QMainWindow, public WidgetBase
{
    Q_OBJECT

public:
	ModBusWindowBase(QWidget* parent = nullptr, const std::string& _id="");
	virtual ~ModBusWindowBase() = default;
	virtual bool onInitialize(const std::string&) override;
	virtual bool onInitialize() = 0;
	virtual void onUpdate() = 0;
	virtual void onFinalize() = 0;
	virtual void onShow() = 0;

protected:
    Ui::MainWindow *ui;
};