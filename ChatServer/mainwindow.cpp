#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_chatserver=new ChatServer(this);

    connect(m_chatserver,&ChatServer::logMessage,this,&MainWindow::logMessage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_StartStopButton_clicked()
{
    if (m_chatserver->isListening()) {
        m_chatserver->stopServer();
        ui->StartStopButton->setText("启动服务器");
        logMessage("服务器已停止");
    } else {
        if (!m_chatserver->listen(QHostAddress::Any, 1967)) {
            QMessageBox::critical(this, "错误", "无法启动服务器");
            return;
        }
        logMessage("服务器已经启动");
        ui->StartStopButton->setText("停止服务器");
    }
}

void MainWindow::logMessage(QString msg)
{
    ui->logEditor->appendPlainText(msg);
}
