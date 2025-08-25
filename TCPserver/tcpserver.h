#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <QWidget>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QHostAddress>
#include <QDir>
#include <QStandardPaths>
#include "dbopr.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class TCPserver;
}
QT_END_NAMESPACE

class TCPserver : public QWidget
{
    Q_OBJECT

public:
    TCPserver(QWidget *parent = nullptr);
    ~TCPserver();

private slots:
    void startServer();
    void stopServer();
    void newConnection();
    void readData();
    void clientDisconnected();
    void queryUsrInfo(); // 查询用户信息
    void importUserData(); // 导入用户数据
    
    // 用户数据处理方法
    void processUserLogin(QTcpSocket *clientSocket, const QString &message);
    void processUserRegister(QTcpSocket *clientSocket, const QString &message);
    void processUserLogout(QTcpSocket *clientSocket, const QString &message);
    void processUserTextMessage(QTcpSocket *clientSocket, const QString &message);
    void processSyncUsers(QTcpSocket *clientSocket, const QString &message);
    void processHeartbeat(QTcpSocket *clientSocket, const QString &message);

private:
    // UI设置函数
    void setupUI();
    void setupWindow();
    QWidget* createTitleWidget();
    QWidget* createConfigWidget();
    QWidget* createButtonWidget();
    QWidget* createStatusWidget();
    QWidget* createLogWidget();
    QWidget* createQueryResultWidget(); // 创建查询结果显示区域
    void connectSignals();
    
    // 服务器功能函数
    bool loadConfig();
    void updateServerStatus(const QString &status);
    
    // 文件传输功能函数
    void processFileTransfer(QTcpSocket *clientSocket, const QByteArray &data);
    void parseFileHeader(QTcpSocket *clientSocket, const QString &header);
    void saveFileData(QTcpSocket *clientSocket, const QByteArray &data);
    void finishFileTransfer(QTcpSocket *clientSocket);
    
    Ui::TCPserver *ui;
    QTcpServer *tcpServer;
    QList<QTcpSocket*> clients;
    
    // UI components
    QTextEdit *logTextEdit;
    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *queryButton; // 查询按钮
    QPushButton *importButton; // 导入用户数据按钮
    QLabel *statusLabel;
    QLineEdit *ipLineEdit;
    QLineEdit *portLineEdit;
    QTextEdit *queryResultTextEdit; // 查询结果显示区域
    
    // Configuration
    QString serverIP;
    quint16 serverPort;
    
    // 文件传输相关
    struct FileTransferInfo {
        QString fileName;
        qint64 fileSize;
        qint64 receivedSize;
        QFile *file;
        bool isReceiving;
        QByteArray buffer;
    };
    
    // 用户连接映射
    QMap<QTcpSocket*, QString> userSocketMap; // 存储socket与用户名的映射关系
    
    QMap<QTcpSocket*, FileTransferInfo> fileTransfers;
};
#endif // TCPSERVER_H
