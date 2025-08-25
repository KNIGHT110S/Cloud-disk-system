#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QWidget>
#include <QTcpSocket>
#include <QTimer>
#include <QDateTime>
#include <QFileDialog>
#include <QTextStream>
#include <QFileInfo>
#include "logindialog.h" // 添加登录对话框头文件

QT_BEGIN_NAMESPACE
namespace Ui {
class TCPclient;
}
QT_END_NAMESPACE

class TCPclient : public QWidget
{
    Q_OBJECT

public:
    TCPclient(QWidget *parent = nullptr);
    ~TCPclient();
    void loadclient();

private:
    Ui::TCPclient *ui;
    QString client_IP;
    quint16 client_port;
    QTcpSocket *tcpSocket;
    QTimer *heartbeatTimer;
    QTimer *reconnectTimer;
    bool isConnected;
    bool autoReconnect;
    int reconnectAttempts;
    int maxReconnectAttempts;
    
    // 登录相关
    LoginDialog *loginDialog;
    QString currentUsername;
    bool isLoggedIn;
    
    // 多种登录格式尝试
    QStringList currentLoginFormats;
    int currentLoginFormatIndex;
    QString lastUsername;
    QString lastPassword;
    
    void updateUI();
    void updateConnectionStatus(bool connected);
    void appendMessage(const QString &message, const QString &type = "info");
    void updateLoginStatus(); // 更新登录状态UI
    
public slots:
    void connectToServer(const QString &ip, quint16 port);//连接服务器
    void onConnected();//连接服务器成功
    void onDisconnected();//断开服务器
    void onReadyRead();//读取服务器数据
    void onError(QAbstractSocket::SocketError error);//错误处理
    
private slots:
    void on_connectButton_clicked();
    void on_disconnectButton_clicked();
    void on_sendButton_clicked();
    void on_clearButton_clicked();
    void on_saveLogButton_clicked();
    void on_sendLineEdit_returnPressed();
    void sendHeartbeat();
    void onHeartbeatTimeout();
    void attemptReconnect();
    void resetReconnectAttempts();
    void on_sendFileButton_clicked();
    void sendFile(const QString &filePath);
    void on_saveConfigButton_clicked();
    void saveConfig();
    
    // 登录相关槽函数
    void on_loginButton_clicked(); // 登录按钮
    void on_logoutButton_clicked(); // 注销按钮
    void onLoginSuccessful(); // 登录成功处理
    void syncUserInfoWithServer(); // 同步用户信息到服务器

};
#endif // TCPCLIENT_H
