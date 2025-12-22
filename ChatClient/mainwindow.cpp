#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include <QJsonValue>
#include <QJsonObject>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
    m_chatClient = new ChatClient(this);

    connect(m_chatClient,&ChatClient::connected,this,&MainWindow::connectedToServer);
    connect(m_chatClient,&ChatClient::jsonReceived,this,&MainWindow::jsonReceived);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btSay_clicked()
{
    QString message = ui->sayLineEdit->text();
    if(!message.isEmpty()){
        m_chatClient->sendMessage(message);
        ui->sayLineEdit->clear();   //发送完消息后清空输入框
    }
}


void MainWindow::on_btQuit_clicked()
{
    m_chatClient->disconnectFromHost();
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);

    for(auto aItem : ui->userListWidget->findItems(ui->UserName->text(),Qt::MatchExactly)){
        ui->userListWidget->removeItemWidget(aItem);
        delete aItem;
    }
}


void MainWindow::on_btLogin_clicked()
{
    if(ui->UserName->text().isEmpty()){   //用户名为空时
        ui->errorLabel->setText("\t            User Name Is Empty");
        ui->errorLabel->setStyleSheet("QLabel { color : red; }");
        return;
    }

    m_chatClient->disconnectFromHost();
    m_chatClient->connectToServer(QHostAddress(ui->IPAddress->text()),1967);
}

void MainWindow::connectedToServer()
{
    m_chatClient->sendMessage(ui->UserName->text(),"login");
}

void MainWindow::messageReceived(const QString &sender,const QString &text)
{
    ui->roomTextEdit->append(QString("%1 : %2").arg(sender).arg(text));
}

void MainWindow::jsonReceived(const QJsonObject &docObj)
{
    const QJsonValue typeVal = docObj.value("type");
    if(typeVal.isNull() || !typeVal.isString())
        return;

    if(typeVal.toString().compare("message",Qt::CaseInsensitive) == 0){
        const QJsonValue textVal = docObj.value("text");
        const QJsonValue senderVal = docObj.value("sender");

        if(textVal.isNull() || !textVal.isString())
            return;

        if(senderVal.isNull() || !senderVal.isString())
            return;

        messageReceived(senderVal.toString(),textVal.toString());
    }
    else if(typeVal.toString().compare("loginError",Qt::CaseInsensitive) == 0){
        ui->errorLabel->setText("\t            User Name Repeat");
        ui->errorLabel->setStyleSheet("QLabel { color : red; }");
    }
    else if(typeVal.toString().compare("newUser",Qt::CaseInsensitive) == 0){
        const QJsonValue userNameVal = docObj.value("userName");

        if(userNameVal.isNull() || !userNameVal.isString())
            return;

        ui->errorLabel->clear();
        ui->stackedWidget->setCurrentWidget(ui->ChatPage);
        userJoined(userNameVal.toString());
    }
    else if(typeVal.toString().compare("userDisconnected",Qt::CaseInsensitive) == 0){
        const QJsonValue userNameVal = docObj.value("userName");

        if(userNameVal.isNull() || !userNameVal.isString())
            return;

        userLeft(userNameVal.toString());
    }
    else if(typeVal.toString().compare("userList",Qt::CaseInsensitive) == 0){
        const QJsonValue userListVal = docObj.value("userList");
        if(userListVal.isNull() || !userListVal.isArray())
            return;

        userListReceived(userListVal.toVariant().toStringList());
    }
}

void MainWindow::userJoined(const QString &userName)
{
    ui->userListWidget->addItem(userName);
}

void MainWindow::userLeft(const QString &userName)
{
    for(auto aItem : ui->userListWidget->findItems(userName,Qt::MatchExactly)){
        ui->userListWidget->removeItemWidget(aItem);
        delete aItem;
    }
}

void MainWindow::userListReceived(const QStringList &list)
{
    ui->userListWidget->clear();
    ui->userListWidget->addItems(list);
}
