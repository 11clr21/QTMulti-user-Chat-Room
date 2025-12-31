#include "severwork.h"
#include <QDataStream>
#include<QJsonObject>
#include<QJsonDocument>

SeverWork::SeverWork(QObject *parent)
    : QObject{parent}
{
    m_severSocket = new QTcpSocket(this);
    connect(m_severSocket,&::QTcpSocket::readyRead,this,&SeverWork::onReadyRead);
    connect(m_severSocket, &QTcpSocket::disconnected, this, &SeverWork::disconnectedFromClient);

}

bool SeverWork::setsocketDescriptor(qintptr socketDescriptor)
{
    return m_severSocket->setSocketDescriptor(socketDescriptor);
}

QString SeverWork::userName()
{
    return m_userName;
}

void SeverWork::setUserName(QString user)
{
    m_userName=user;
}

void SeverWork::onReadyRead()
{
    QByteArray jsonData;
    QDataStream socketStream((m_severSocket));
    socketStream.setVersion(QDataStream::Qt_5_12);

    // start an infinite loop
    for (;;) {
        socketStream.startTransaction();
        socketStream >> jsonData;

        if (socketStream.commitTransaction()) {
            //emit logMessage(QString::fromUtf8(jsonData));
            //sendMessage("I received message");

            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
            if (parseError.error == QJsonParseError::NoError) {

                if (jsonDoc.isObject()) { // and is JSON object
                    emit logMessage(QJsonDocument(jsonDoc).toJson(QJsonDocument::Compact));
                    emit jsonReceived(this, jsonDoc.object()); // parse the JSON
                }
            }
        } else {
            break;
        }
    }
}

void SeverWork::sendMessage(const QString &text, const QString &type)
{
    if (m_severSocket->state() != QAbstractSocket::ConnectedState)
        return;

    if (!text.isEmpty()) {
        // create a QDataStream operating on the socket
        QDataStream serverStream(m_severSocket);
        serverStream.setVersion(QDataStream::Qt_5_12);

        // Create the JSON we want to send
        QJsonObject message;
        message["type"] = type;
        message["text"] = text;

        // send the JSON using QDataStream
        serverStream << QJsonDocument(message).toJson();
    }
}

void SeverWork::sendJson(const QJsonObject &json)
{
    const QByteArray jsonData = QJsonDocument(json).toJson(QJsonDocument::Compact);
    emit logMessage(QLatin1String("Sending to ") + userName() + QLatin1String(" - ") +
                    QString::fromUtf8(jsonData));

    QDataStream socketStream(m_severSocket);
    socketStream.setVersion(QDataStream::Qt_5_7);
    socketStream << jsonData;
}
