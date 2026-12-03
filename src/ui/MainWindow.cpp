#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QFile>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(std::make_unique<Ui::MainWindow>())
{
    ui->setupUi(this);

    // 从 Qt 资源读取样式，保持从任意工作目录启动时的外观一致。
    QFile styleFile(QStringLiteral(":/styles/main-window.qss"));
    if (styleFile.open(QIODevice::ReadOnly)) {
        setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    } else {
        qWarning("Unable to load the main window stylesheet");
    }
}

MainWindow::~MainWindow() = default;
