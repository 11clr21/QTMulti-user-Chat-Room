#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include<QJsonValue>
#include<qjsonobject.h>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    m_chatclient = new ChatClient(this);

    connect(m_chatclient, &ChatClient::connected, this, &MainWindow::connectedToServer);
    //connect(m_chatclient, &ChatClient::messageReceived, this, &MainWindow::messageReceived);
    connect(m_chatclient, &ChatClient::jsonReceived, this, &MainWindow::jsonReceived);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_LoginButton_clicked()
{
    m_chatclient->connectToServer(QHostAddress(ui->severEdit->text()), 1967);

}


void MainWindow::on_sayButton_clicked()
{
    if (!ui->sayLineEdit->text().isEmpty())
        m_chatclient->sendMessage(ui->sayLineEdit->text());
}


void MainWindow::on_logoutButton_clicked()
{
    m_chatclient->disconnectFromHost();
    ui->stackedWidget->setCurrentWidget(ui->loginPage);

    for ( auto aItem : ui->userListWidget->findItems(ui->userNameEdit->text(), Qt::MatchExactly)) {
        qDebug("remove");
        ui->userListWidget->removeItemWidget(aItem);
        delete aItem;
    }
}

void MainWindow::connectedToServer()
{
    ui->stackedWidget->setCurrentWidget(ui->chatPage);
    m_chatclient->sendMessage(ui->userNameEdit->text(), "login");


}

void MainWindow::messageReceived(const QString &sender,const QString &text)
{
    ui->roomTextEdit->append(QString("%1:%2").arg(sender).arg(text));
}

void MainWindow::jsonReceived(const QJsonObject &docObj)
{
    const QJsonValue typeVal = docObj.value("type");
    if (typeVal.isNull() || !typeVal.isString())
        return;

    if (typeVal.toString().compare("message", Qt::CaseInsensitive) == 0) {
        const QJsonValue textVal = docObj.value("text");
        const QJsonValue senderVal = docObj.value("sender");

        if (textVal.isNull() || !textVal.isString())
            return;

        if (senderVal.isNull() || !senderVal.isString())
            return;


        messageReceived(senderVal.toString(),textVal.toString());

    }
    else if (typeVal.toString().compare("newuser", Qt::CaseInsensitive) == 0) {
        const QJsonValue usernameVal = docObj.value("username");
        if (usernameVal.isNull() || !usernameVal.isString())
            return;

        userjoined(usernameVal.toString());

    }
    else if (typeVal.toString().compare("userdisconnected", Qt::CaseInsensitive) == 0) {
        const QJsonValue usernameVal = docObj.value("username");
        if (usernameVal.isNull() || !usernameVal.isString())
            return;

        userLsfted(usernameVal.toString());
    }
    else if (typeVal.toString().compare("userlist", Qt::CaseInsensitive) == 0) {
        const QJsonValue userlistVal = docObj.value("userlist");
        if (userlistVal.isNull() || !userlistVal.isArray())
            return;

        qDebug() << userlistVal.toVariant().toStringList();
        userlistReceived(userlistVal.toVariant().toStringList());
    }
}

void MainWindow::userjoined(const QString &user)
{
    ui->userListWidget->addItem(user);
    ui->userListWidget->update();
    ui->userListWidget->repaint();
}

void MainWindow::userLsfted(const QString &user)
{
    for ( auto aItem : ui->userListWidget->findItems(user, Qt::MatchExactly)) {
        qDebug("remove");
        ui->userListWidget->removeItemWidget(aItem);
         delete aItem;
    }
}


