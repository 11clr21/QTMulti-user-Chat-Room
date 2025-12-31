#ifndef SEVERWORK_H
#define SEVERWORK_H

#include <QObject>
#include <QTcpSocket>

class SeverWork : public QObject
{
    Q_OBJECT
public:
    explicit SeverWork(QObject *parent = nullptr);
    virtual bool setsocketDescriptor(qintptr socketDescriptor);

    QString userName();
    void setUserName(QString user);

signals:
    void logMessage(const QString &msg);
    void jsonReceived(SeverWork *sender, const QJsonObject &docObj);
    void disconnectedFromClient();

private:
    QTcpSocket *m_severSocket;
    QString m_userName;

public slots:
    void onReadyRead();
    void sendMessage(const QString &text, const QString &type = "message");
    void sendJson(const QJsonObject &json);
};

#endif // SEVERWORK_H
