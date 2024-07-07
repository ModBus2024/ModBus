#pragma once
#include<Core/pch.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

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
    Ui::MainWindow *ui;
};