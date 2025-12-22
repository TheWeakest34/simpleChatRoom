#include "chatserver.h"
#include <QJsonValue>
#include <QJsonObject>
#include <QJsonArray>

ChatServer::ChatServer(QObject *parent):
    QTcpServer(parent)
{}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    ServerWorker *worker = new ServerWorker(this);
    if(!worker->setSocketDescriptor(socketDescriptor)){
        worker->deleteLater();
        return;
    }
    connect(worker,&ServerWorker::logMessage,this,&ChatServer::logMessage);
    connect(worker,&ServerWorker::jsonReceived,this,&ChatServer::jsonReceived);
    connect(worker,&ServerWorker::disconnectedFromClient,this,
            std::bind(&ChatServer::userDisconnected,this,worker));

    m_clients.append(worker);
}

void ChatServer::broadcast(const QJsonObject &message)
{
    for(ServerWorker *worker : m_clients){
        worker->sendJson(message);
    }
}

void ChatServer::stopServer()
{
    close();
}

void ChatServer::jsonReceived(ServerWorker *sender, const QJsonObject &docObj)
{
    const QJsonValue typeVal = docObj.value("type");
    if(typeVal.isNull() || !typeVal.isString())
        return;

    if(typeVal.toString().compare("message",Qt::CaseInsensitive) == 0){
        const QJsonValue textVal = docObj.value("text");

        if(textVal.isNull() || !textVal.isString())
            return;

        const QString text = textVal.toString().trimmed();

        if(text.isEmpty())
            return;

        QJsonObject message;
        message["type"] = "message";
        message["text"] = text;
        message["sender"] = sender->getUserName();

        broadcast(message);
    }
    else if(typeVal.toString().compare("login",Qt::CaseInsensitive) == 0){
        const QJsonValue userNameVal = docObj.value("text");

        if(userNameVal.isNull() || !userNameVal.isString())
            return;

        QString userName = userNameVal.toString();
        if(m_UserNames.contains(userName)){   //用户名已存在时
            QJsonObject errorObj;
            errorObj["type"] = "loginError";
            errorObj["message"] = "User Name Repert";
            sender->sendJson(errorObj);
            return;
        }

        emit logMessage("新的用户连接上了");
        m_UserNames.insert(userName);
        sender->setUserName(userName);
        QJsonObject connectedMessage;
        connectedMessage["type"] = "newUser";
        connectedMessage["userName"] = userNameVal.toString();
        broadcast(connectedMessage);

        QJsonObject userListMessage;
        userListMessage["type"] = "userList";
        QJsonArray userList;

        for(ServerWorker *worker : m_clients){
            if(worker == sender)
                userList.append("-> " + worker->getUserName());
            else
                userList.append(worker->getUserName());
        }
        userListMessage["userList"] = userList;
        sender->sendJson(userListMessage);
    }
}

void ChatServer::userDisconnected(ServerWorker *sender)
{
    m_clients.removeAll(sender);
    const QString userName = sender->getUserName();

    if(!userName.isEmpty()){
        m_UserNames.remove(userName);
        QJsonObject disconnectedMessage;
        disconnectedMessage["type"] = "userDisconnected";
        disconnectedMessage["userName"] = userName;
        broadcast(disconnectedMessage);
        emit logMessage(userName + "disconnected");
    }
    sender->deleteLater();
}
