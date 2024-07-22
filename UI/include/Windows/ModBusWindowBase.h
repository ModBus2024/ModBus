#pragma once
#include<Core/pch.h>
#include<Common/SharedData.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ModBusUIFormatHelper;
class ModBusUILayoutHelper;
class ModBusWindowBase : public QMainWindow
{
    Q_OBJECT

public:
	ModBusWindowBase(QWidget* parent = nullptr);
	virtual ~ModBusWindowBase() = default;
	virtual bool onInitialize() = 0;
	virtual void onUpdate() = 0;
	virtual void onFinalize() = 0;
	virtual void onShow() = 0;

protected:
	virtual bool getComponentList(CSS_MAP&);
	virtual bool loadComponentList() = 0;
	virtual void centerComponent(QWidget* _src=nullptr, QWidget* _dst=nullptr) = 0;

protected:
    Ui::MainWindow *ui;
	ModBusUIFormatHelper* m_pFormatHelper;
	ModBusUILayoutHelper* m_pLayoutHelper;

	ecComponentType m_type{ ecComponentType::Window };
    std::unordered_map<std::string, QWidget*> m_componentList;

};