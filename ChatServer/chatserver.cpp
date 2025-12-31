#include "chatserver.h"
#include "severwork.h"
#include<QJsonValue>
#include<qjsonobject.h>
#include <QJsonArray>

ChatServer::ChatServer(QObject *parent) :
    QTcpServer(parent)
{
}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    SeverWork *worker = new SeverWork(this);
    if (!worker->setsocketDescriptor(socketDescriptor)) {
        worker->deleteLater();
        return;
    }
    connect(worker, &SeverWork::logMessage, this, &ChatServer::logMessage);
    connect(worker, &SeverWork::jsonReceived, this, &ChatServer::jsonReceived);
    connect(worker, &SeverWork::disconnectedFromClient, this, std::bind(&ChatServer::userDisconnected, this, worker));
    m_cliants.append(worker);
    emit logMessage("已连接新用户");
}

void ChatServer::broadcast(const QJsonObject &message, SeverWork *exclude)
{
    for(SeverWork *worker:m_cliants){
        worker->sendJson(message);
    }
}

void ChatServer::stopServer()
{
    close();
}

void ChatServer::jsonReceived(SeverWork *sender, const QJsonObject &docObj)
{
    const QJsonValue typeVal = docObj.value("type");
    if (typeVal.isNull() || !typeVal.isString())
        return;

    if (typeVal.toString().compare("message", Qt::CaseInsensitive) == 0) {
        const QJsonValue textVal = docObj.value("text");
        if (textVal.isNull() || !textVal.isString())
            return;

        const QString text = textVal.toString().trimmed();
        if (text.isEmpty())
            return;

        QJsonObject message;
        message["type"] = "message";
        message["text"] = text;
        message["sender"] = sender->userName();

        broadcast(message, sender);
    }
    else if (typeVal.toString().compare("login", Qt::CaseInsensitive) == 0) {
        const QJsonValue usernameVal = docObj.value("username");
        if (usernameVal.isNull() || !usernameVal.isString())
            return;

        sender->setUserName(usernameVal.toString());
        QJsonObject connectedMessage;
        connectedMessage["type"] = "newuser";
        connectedMessage["username"] = usernameVal.toString();
        broadcast(connectedMessage, sender);


        //send user list to new logined user
        QJsonObject userlistMessage;
        userlistMessage["type"] = "userlist";
        QJsonArray userlist;
        for (SeverWork *worker : m_cliants) {
            if (worker == sender)
                userlist.append(worker->userName() + "**");
            else
                userlist.append(worker->userName());
        }
        userlistMessage["userlist"] = userlist;
        sender->sendJson(userlistMessage);
    }
}

void ChatServer::userDisconnected(SeverWork *sender)
{
    m_cliants.removeAll(sender);
    const QString userName = sender->userName();
    if (!userName.isEmpty()) {
        QJsonObject disconnectedMessage;
        disconnectedMessage["type"] = "userdisconnected";
        disconnectedMessage["username"] = userName;
        broadcast(disconnectedMessage, nullptr);
        emit logMessage(userName + " 断开连接");
    }
    sender->deleteLater();
}
