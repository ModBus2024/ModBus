#pragma once
#include<Core/pch.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ModBusUIDrawHelper;
class ModBusMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    ModBusMainWindow(QWidget *parent = nullptr);
    ~ModBusMainWindow();

    bool onInitialize();
    void onUpdate();

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    Ui::MainWindow *ui;
    ModBusUIDrawHelper* m_pDrawHelper;
};
