#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btSay_clicked()
{

}


void MainWindow::on_btQuit_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
}


void MainWindow::on_btLogin_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->ChatPage);
}

