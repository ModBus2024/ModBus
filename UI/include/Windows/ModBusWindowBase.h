#pragma once
#include<Core/pch.h>
#include<Common/SharedData.h>
#include<Component/Interface/WidgetBase.h>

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
	virtual bool onInitialize(const std::string&) override { return true; };
	virtual bool onInitialize() = 0;
	virtual void onUpdate() = 0;
	virtual void onFinalize() = 0;
	virtual void onShow() = 0;

public:
	virtual bool makeChildList(CSS_MAP&) override;
	virtual bool initChilds() = 0;
    virtual bool setStyle() = 0;
    virtual std::string getStyle() = 0;
    virtual bool addLayout() = 0;

public:
    MOD_FORCE_INLINE virtual void setType(const ecComponentType& _type) = 0;

protected:
	virtual void centerComponent(QWidget* _src=nullptr, QWidget* _dst=nullptr) = 0;

protected:
    Ui::MainWindow *ui;
};