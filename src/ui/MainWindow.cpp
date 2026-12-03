#include "MainWindow.h"
#include "ui_MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(std::make_unique<Ui::MainWindow>())
{
    // 窗口属性与中央布局统一由 Qt Designer 表单管理。
    ui->setupUi(this);
}

MainWindow::~MainWindow() = default;
