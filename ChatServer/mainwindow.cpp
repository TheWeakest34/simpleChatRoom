#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btStartStop_clicked()
{
    static bool started = false;
    if(started){
        ui->btStartStop->setText("启动服务器");
        logMessage("服务器已停止");

    } else{
        ui->btStartStop->setText("停止服务器");
        logMessage("服务器已启动");
    }
    started = !started;
}

void MainWindow::logMessage(const QString &msg)
{
    ui->LogEditor->appendPlainText(msg);
}

