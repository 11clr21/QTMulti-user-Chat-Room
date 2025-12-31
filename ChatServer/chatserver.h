#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QObject>
#include <severwork.h>

class ChatServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit ChatServer(QObject *parent = nullptr);

protected:
    void incomingConnection(qintptr socketDescriptor) override;
    QVector<SeverWork*>m_cliants;

    void broadcast(const QJsonObject &message, SeverWork *exclude);

signals:
    void logMessage(const QString&msg);

public slots:
    void stopServer();
    void jsonReceived(SeverWork *sender, const QJsonObject &docObj);
    void userDisconnected(SeverWork*sender);

};

#endif // CHATSERVER_H
