#include "tcpclient.h"
#include "./ui_tcpclient.h"
#include<QFile>
#include <QByteArray>
#include<QDebug>
#include<QMessageBox>
#include<QStringList>
#include<QTimer>
#include<QDateTime>
#include<QFileDialog>
#include<QTextStream>
#include<QRegularExpression>

TCPclient::TCPclient(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TCPclient)
    , isConnected(false)
    , autoReconnect(true)
    , reconnectAttempts(0)
    , maxReconnectAttempts(5)
    , isLoggedIn(false)
    , currentLoginFormatIndex(0)
    , lastUsername("")
    , lastPassword("")
{
    ui->setupUi(this);
    
    // 初始化TCP Socket
    tcpSocket = new QTcpSocket(this);
    
    // 初始化心跳定时器
    heartbeatTimer = new QTimer(this);
    heartbeatTimer->setInterval(30000); // 30秒心跳
    
    // 初始化重连定时器
    reconnectTimer = new QTimer(this);
    reconnectTimer->setSingleShot(true);
    reconnectTimer->setInterval(5000); // 5秒后重连
    
    // 初始化登录对话框
    loginDialog = new LoginDialog(this);
    
    // 连接信号和槽
    connect(tcpSocket, &QTcpSocket::connected, this, &TCPclient::onConnected);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &TCPclient::onDisconnected);
    connect(tcpSocket, &QTcpSocket::readyRead, this, &TCPclient::onReadyRead);
    connect(tcpSocket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, &TCPclient::onError);
    connect(heartbeatTimer, &QTimer::timeout, this, &TCPclient::sendHeartbeat);
    connect(reconnectTimer, &QTimer::timeout, this, &TCPclient::attemptReconnect);
    
    // 初始化UI状态
    updateUI();
    loadclient();
    
    // 设置回车键发送消息
    connect(ui->sendLineEdit, &QLineEdit::returnPressed, this, &TCPclient::on_sendLineEdit_returnPressed);
    
    // 显示登录对话框
    QTimer::singleShot(100, this, &TCPclient::on_loginButton_clicked);
}

TCPclient::~TCPclient()
{
    if (tcpSocket->state() == QAbstractSocket::ConnectedState) {
        tcpSocket->disconnectFromHost();
    }
    delete ui;
}

void TCPclient::loadclient()
{
    // 首先尝试从配置文件加载默认值
    QFile file(":/client.config");
    if(file.open(QIODeviceBase::ReadOnly))
    {
        QByteArray clientinfo=file.readAll();
        QString clientdata=QString::fromUtf8(clientinfo);
        file.close();
        
        // 解析配置文件数据
        QStringList lines = clientdata.split('\n', Qt::SkipEmptyParts);
        if (lines.size() >= 2)
        {
            QString serverIP = lines[0].trimmed();    // 服务器IP地址
            int serverPort = lines[1].trimmed().toInt(); // 服务器端口号
            
            // 更新UI显示
            ui->ipLineEdit->setText(serverIP);
            ui->portLineEdit->setText(QString::number(serverPort));
            
            qDebug() << "配置加载成功 - Server IP:" << serverIP << "Port:" << serverPort;
            appendMessage(QString("配置加载成功 - 服务器: %1:%2").arg(serverIP).arg(serverPort), "system");
        }
        else
        {
            // 设置默认值
            ui->ipLineEdit->setText("127.0.0.1");
            ui->portLineEdit->setText("8888");
            appendMessage("配置文件格式错误，使用默认值", "warning");
        }
    }
    else{
        // 设置默认值
        ui->ipLineEdit->setText("127.0.0.1");
        ui->portLineEdit->setText("8888");
        appendMessage("无法打开配置文件，使用默认值", "warning");
    }
    
    qDebug() << "配置已加载到UI";
}

void TCPclient::connectToServer(const QString &ip, quint16 port)
{
    if (tcpSocket->state() == QAbstractSocket::ConnectedState) {
        appendMessage("已经连接到服务器", "warning");
        return;
    }
    
    appendMessage(QString("正在连接到服务器 %1:%2...").arg(ip).arg(port), "info");
    ui->infoLabel->setText("正在连接...");
    tcpSocket->connectToHost(ip, port);
}

void TCPclient::onConnected()
{
    isConnected = true;
    updateConnectionStatus(true);
    heartbeatTimer->start();
    resetReconnectAttempts();
    reconnectTimer->stop();
    
    QString msg = QString("已成功连接到服务器 %1:%2")
                     .arg(tcpSocket->peerAddress().toString())
                     .arg(tcpSocket->peerPort());
    appendMessage(msg, "success");
    ui->infoLabel->setText("连接成功");
    
    // 如果是重连且之前用户已登录，提示用户重新登录
    // 不自动发送登录消息，避免登录失败问题
    if (!currentUsername.isEmpty()) {
        appendMessage("重连成功，请重新登录...", "info");
        isLoggedIn = false; // 重置登录状态
        updateUI();
        
        // 提示用户重新登录
        QTimer::singleShot(1000, this, [this]() {
            QMessageBox::information(this, "重新登录", "连接已恢复，请重新登录您的账号。");
            on_loginButton_clicked();
        });
    }
    
    qDebug() << "TCP连接成功";
}

void TCPclient::onDisconnected()
{
    isConnected = false;
    updateConnectionStatus(false);
    heartbeatTimer->stop();
    
    appendMessage("与服务器断开连接", "warning");
    ui->infoLabel->setText("连接断开");
    
    // 启动自动重连
    if (autoReconnect && reconnectAttempts < maxReconnectAttempts) {
        appendMessage(QString("将在5秒后尝试重连 (第%1次尝试)").arg(reconnectAttempts + 1), "info");
        reconnectTimer->start();
    } else if (reconnectAttempts >= maxReconnectAttempts) {
        appendMessage("已达到最大重连次数，停止自动重连", "error");
    }
    
    qDebug() << "TCP连接断开";
}

void TCPclient::onReadyRead()
{
    QByteArray data = tcpSocket->readAll();
    QString message = QString::fromUtf8(data);
    
    appendMessage(QString("收到: %1").arg(message), "receive");
    qDebug() << "收到服务器数据:" << message;
    
    // 解析服务器响应 - 使用更灵活的消息解析
    // 记录原始消息用于调试
    qDebug() << "处理服务器消息:" << message;
    
    // 提取服务器消息中的关键信息
    bool containsLoginFailed = message.contains("LOGIN_FAILED", Qt::CaseInsensitive) || 
                              message.contains("登录失败", Qt::CaseInsensitive) || 
                              message.contains("用户名或密码错误", Qt::CaseInsensitive) || 
                              message.contains("验证失败", Qt::CaseInsensitive);
    
    bool containsLoginSuccess = message.contains("LOGIN_SUCCESS", Qt::CaseInsensitive) || 
                               message.contains("登录成功", Qt::CaseInsensitive) || 
                               (message.contains("欢迎", Qt::CaseInsensitive) && !containsLoginFailed);
    
    qDebug() << "消息包含登录失败信息:" << containsLoginFailed;
    qDebug() << "消息包含登录成功信息:" << containsLoginSuccess;
    
    // 检查是否是登录响应消息 - 优先处理失败情况
    if (containsLoginFailed) {
        // 登录失败处理 - 更灵活地匹配服务器返回的错误格式
        isLoggedIn = false;
        currentUsername.clear();
        
        // 提取错误信息（如果有）
        QString errorMsg = "用户名或密码错误";
        
        // 尝试多种格式提取错误信息
        QRegularExpression re("LOGIN_FAILED:([^\n]*)\n?");
        QRegularExpressionMatch match = re.match(message);
        if (match.hasMatch()) {
            errorMsg = match.captured(1).trimmed();
        }
        
        appendMessage(QString("用户 %1 登录失败: %2").arg(loginDialog->getUsername()).arg(errorMsg), "error");
        ui->infoLabel->setText("登录失败");
        updateUI();
        
        // 尝试下一种登录格式
        currentLoginFormatIndex++;
        if (currentLoginFormatIndex < currentLoginFormats.size() && !lastUsername.isEmpty() && !lastPassword.isEmpty()) {
            // 尝试下一种登录格式
            QString nextFormat = currentLoginFormats[currentLoginFormatIndex];
            QString nextLoginMessage = nextFormat.arg(lastUsername).arg(lastPassword);
            
            qDebug() << "尝试下一种登录格式:" << nextLoginMessage;
            appendMessage(QString("尝试另一种登录格式 (%1/%2)...").arg(currentLoginFormatIndex + 1).arg(currentLoginFormats.size()), "info");
            
            // 发送新的登录消息
            tcpSocket->write(nextLoginMessage.toUtf8());
            tcpSocket->flush();
            return; // 不显示错误对话框，等待下一次响应
        }
        
        // 如果所有格式都尝试失败，提示用户重新登录
        QTimer::singleShot(500, this, [this, errorMsg]() {
            QMessageBox::warning(this, "登录失败", errorMsg + "，请重新登录！");
            on_loginButton_clicked();
        });
    } 
    // 检查是否是登录成功消息
    else if (containsLoginSuccess) {
        // 登录成功处理
        isLoggedIn = true;
        appendMessage(QString("用户 %1 登录成功").arg(currentUsername), "success");
        ui->infoLabel->setText("登录成功");
        updateUI();
        
        // 重置登录尝试变量
        currentLoginFormatIndex = 0;
        lastUsername = "";
        lastPassword = "";
        
        // 立即发送一次心跳包更新在线状态
        QTimer::singleShot(500, this, &TCPclient::sendHeartbeat);
        
        // 同步用户信息到服务器
        QTimer::singleShot(1000, this, &TCPclient::syncUserInfoWithServer);
    }
}

void TCPclient::onError(QAbstractSocket::SocketError error)
{
    QString errorString = tcpSocket->errorString();
    appendMessage(QString("连接错误: %1").arg(errorString), "error");
    ui->infoLabel->setText("连接失败");
    
    isConnected = false;
    updateConnectionStatus(false);
    heartbeatTimer->stop();
    
    // 如果是连接错误且启用自动重连
    if (error == QAbstractSocket::ConnectionRefusedError || 
        error == QAbstractSocket::NetworkError ||
        error == QAbstractSocket::HostNotFoundError) {
        if (autoReconnect && reconnectAttempts < maxReconnectAttempts) {
            appendMessage(QString("将在5秒后尝试重连 (第%1次尝试)").arg(reconnectAttempts + 1), "info");
            reconnectTimer->start();
        }
    }
    
    qDebug() << "TCP连接错误:" << errorString;
}

void TCPclient::updateUI()
{
    // 更新连接状态UI
    updateConnectionStatus(isConnected);
    
    // 更新登录状态UI
    updateLoginStatus();
    
    // 根据连接状态启用/禁用控件
    ui->connectButton->setEnabled(!isConnected);
    ui->disconnectButton->setEnabled(isConnected);
    ui->sendButton->setEnabled(isConnected && isLoggedIn);
    ui->sendLineEdit->setEnabled(isConnected && isLoggedIn);
    ui->sendFileButton->setEnabled(isConnected && isLoggedIn);
}

void TCPclient::updateConnectionStatus(bool connected)
{
    ui->connectButton->setEnabled(!connected);
    ui->disconnectButton->setEnabled(connected);
    ui->sendButton->setEnabled(connected);
    ui->sendLineEdit->setEnabled(connected);
    
    if (connected) {
        ui->statusLabel->setText("已连接");
        ui->statusLabel->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold; padding: 5px 10px; border-radius: 4px;");
    } else {
        ui->statusLabel->setText("未连接");
        ui->statusLabel->setStyleSheet("background-color: #e74c3c; color: white; font-weight: bold; padding: 5px 10px; border-radius: 4px;");
    }
}

void TCPclient::appendMessage(const QString &message, const QString &type)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString coloredMessage;
    
    if (type == "send") {
        coloredMessage = QString("<span style='color: #2980b9;'>[%1] 发送: %2</span>").arg(timestamp, message);
    } else if (type == "receive") {
        coloredMessage = QString("<span style='color: #27ae60;'>[%1] %2</span>").arg(timestamp, message);
    } else if (type == "error") {
        coloredMessage = QString("<span style='color: #e74c3c;'>[%1] 错误: %2</span>").arg(timestamp, message);
    } else if (type == "warning") {
        coloredMessage = QString("<span style='color: #f39c12;'>[%1] 警告: %2</span>").arg(timestamp, message);
    } else if (type == "success") {
        coloredMessage = QString("<span style='color: #27ae60;'>[%1] %2</span>").arg(timestamp, message);
    } else if (type == "system") {
        coloredMessage = QString("<span style='color: #8e44ad;'>[%1] 系统: %2</span>").arg(timestamp, message);
    } else {
        coloredMessage = QString("<span style='color: #2c3e50;'>[%1] %2</span>").arg(timestamp, message);
    }
    
    ui->receiveTextEdit->append(coloredMessage);
    
    // 自动滚动到底部
    QTextCursor cursor = ui->receiveTextEdit->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->receiveTextEdit->setTextCursor(cursor);
}

// UI槽函数实现
void TCPclient::on_connectButton_clicked()
{
    QString ip = ui->ipLineEdit->text().trimmed();
    QString portText = ui->portLineEdit->text().trimmed();
    
    if (ip.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请输入服务器IP地址！");
        return;
    }
    
    bool ok;
    quint16 port = portText.toUShort(&ok);
    if (!ok || port == 0) {
        QMessageBox::warning(this, "输入错误", "请输入有效的端口号！");
        return;
    }
    
    // 保存连接信息用于重连
    client_IP = ip;
    client_port = port;
    
    // 重新启用自动重连
    autoReconnect = true;
    reconnectAttempts = 0;
    
    connectToServer(ip, port);
}

void TCPclient::on_disconnectButton_clicked()
{
    if (tcpSocket->state() == QAbstractSocket::ConnectedState) {
        // 禁用自动重连，因为这是用户主动断开
        autoReconnect = false;
        // 重置重连尝试次数
        reconnectAttempts = 0;
        tcpSocket->disconnectFromHost();
        appendMessage("主动断开连接，已禁用自动重连", "info");
    }
}

void TCPclient::on_sendButton_clicked()
{
    // 检查是否已登录
    if (!isLoggedIn) {
        QMessageBox::warning(this, "未登录", "请先登录后再发送消息！");
        on_loginButton_clicked();
        return;
    }
    
    // 获取消息内容
    QString message = ui->sendLineEdit->text().trimmed();
    
    // 检查消息是否为空
    if (message.isEmpty()) {
        QMessageBox::warning(this, "发送失败", "消息不能为空！");
        return;
    }
    
    // 检查连接状态
    if (!tcpSocket->isOpen() || tcpSocket->state() != QAbstractSocket::ConnectedState) {
        QMessageBox::critical(this, "发送失败", "未连接到服务器！");
        return;
    }
    
    // 添加消息类型前缀和用户名
    QString fullMessage = QString("TEXT:%1:%2").arg(currentUsername).arg(message);
    
    // 发送消息
    QByteArray data = fullMessage.toUtf8();
    qint64 bytesWritten = tcpSocket->write(data);
    
    if (bytesWritten > 0) {
        // 在消息框中显示发送的消息
        appendMessage("[" + currentUsername + "] " + message, "sent");
        
        // 清空输入框
        ui->sendLineEdit->clear();
        
        // 更新状态
        ui->infoLabel->setText("已发送 " + QString::number(bytesWritten) + " 字节");
    } else {
        ui->infoLabel->setText("发送失败");
    }
}

void TCPclient::on_clearButton_clicked()
{
    ui->receiveTextEdit->clear();
    appendMessage("消息记录已清空", "system");
    ui->infoLabel->setText("消息已清空");
}

void TCPclient::on_saveLogButton_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, 
                                                   "保存日志文件", 
                                                   QString("tcp_log_%1.txt").arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")),
                                                   "文本文件 (*.txt);;所有文件 (*.*)");
    
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << ui->receiveTextEdit->toPlainText();
            file.close();
            
            appendMessage(QString("日志已保存到: %1").arg(fileName), "success");
            ui->infoLabel->setText("日志保存成功");
        } else {
            QMessageBox::critical(this, "保存失败", "无法保存日志文件！");
            appendMessage("日志保存失败", "error");
        }
    }
}

void TCPclient::on_sendLineEdit_returnPressed()
{
    // 检查是否已登录
    if (!isLoggedIn) {
        QMessageBox::warning(this, "未登录", "请先登录后再发送消息！");
        on_loginButton_clicked();
        return;
    }
    
    // 获取消息内容
    QString message = ui->sendLineEdit->text().trimmed();
    
    // 检查消息是否为空
    if (message.isEmpty()) {
        return;
    }
    
    // 检查连接状态
    if (!tcpSocket->isOpen() || tcpSocket->state() != QAbstractSocket::ConnectedState) {
        QMessageBox::critical(this, "发送失败", "未连接到服务器！");
        return;
    }
    
    // 添加消息类型前缀和用户名
    QString fullMessage = QString("TEXT:%1:%2").arg(currentUsername).arg(message);
    
    // 发送消息
    QByteArray data = fullMessage.toUtf8();
    qint64 bytesWritten = tcpSocket->write(data);
    
    if (bytesWritten > 0) {
        // 在消息框中显示发送的消息
        appendMessage("[" + currentUsername + "] " + message, "sent");
        
        // 清空输入框
        ui->sendLineEdit->clear();
        
        // 更新状态
        ui->infoLabel->setText("已发送 " + QString::number(bytesWritten) + " 字节");
    } else {
        ui->infoLabel->setText("发送失败");
    }
}

void TCPclient::on_sendFileButton_clicked()
{
    if (!isConnected) {
        appendMessage("请先连接到服务器", "error");
        return;
    }
    
    QString filePath = QFileDialog::getOpenFileName(this, "选择要发送的文件", "", "所有文件 (*.*)");
    if (!filePath.isEmpty()) {
        sendFile(filePath);
    }
}

void TCPclient::sendFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        appendMessage(QString("无法打开文件: %1").arg(filePath), "error");
        return;
    }
    
    QFileInfo fileInfo(filePath);
    QString fileName = fileInfo.fileName();
    qint64 fileSize = file.size();
    
    // 发送文件头信息
    QString fileHeader = QString("FILE:%1:%2\n").arg(fileName).arg(fileSize);
    tcpSocket->write(fileHeader.toUtf8());
    
    // 发送文件内容
    QByteArray fileData = file.readAll();
    qint64 bytesWritten = tcpSocket->write(fileData);
    
    if (bytesWritten == fileData.size()) {
        appendMessage(QString("文件发送成功: %1 (%2 字节)").arg(fileName).arg(fileSize), "success");
    } else {
        appendMessage(QString("文件发送失败: %1").arg(fileName), "error");
    }
    
    file.close();
}

void TCPclient::on_saveConfigButton_clicked()
{
    saveConfig();
    appendMessage("配置已保存", "success");
}

void TCPclient::saveConfig()
{
    QString ip = ui->ipLineEdit->text().trimmed();
    QString port = ui->portLineEdit->text().trimmed();
    
    QFile file("client.config");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << ip << "\n";
        out << port << "\n";
        file.close();
        qDebug() << "配置已保存到文件";
    } else {
        qDebug() << "无法保存配置文件";
    }
}

void TCPclient::sendHeartbeat()
{
    // 检查连接状态
    if (!tcpSocket->isOpen() || tcpSocket->state() != QAbstractSocket::ConnectedState) {
        return;
    }
    
    // 发送心跳包
    QString heartbeatMessage = "HEARTBEAT";
    if (isLoggedIn) {
        heartbeatMessage += ":" + currentUsername;
    }
    
    tcpSocket->write(heartbeatMessage.toUtf8());
    qDebug() << "Sent heartbeat";
}

void TCPclient::onHeartbeatTimeout()
{
    appendMessage("心跳超时，连接可能已断开", "warning");
    tcpSocket->disconnectFromHost();
}

void TCPclient::attemptReconnect()
{
    reconnectAttempts++;
    appendMessage(QString("正在尝试重连... (第%1次尝试)").arg(reconnectAttempts), "info");
    
    // 使用之前保存的连接信息重新连接
    if (!client_IP.isEmpty() && client_port > 0) {
        tcpSocket->connectToHost(client_IP, client_port);
    }
}

void TCPclient::resetReconnectAttempts()
{
    reconnectAttempts = 0;
}

void TCPclient::updateLoginStatus()
{
    if (isLoggedIn) {
        ui->loginButton->setText("已登录: " + currentUsername);
        ui->logoutButton->setEnabled(true);
    } else {
        ui->loginButton->setText("登录");
        ui->logoutButton->setEnabled(false);
    }
}

void TCPclient::on_loginButton_clicked()
{
    // 如果已登录，显示用户信息
    if (isLoggedIn) {
        QMessageBox::information(this, "用户信息", "当前登录用户: " + currentUsername);
        return;
    }
    
    // 显示登录对话框
    if (loginDialog->exec() == QDialog::Accepted) {
        onLoginSuccessful();
    }
}

void TCPclient::on_logoutButton_clicked()
{
    // 确认注销
    QMessageBox::StandardButton reply = QMessageBox::question(this, "确认注销", 
                                                           "确定要注销当前用户吗？",
                                                           QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        // 保存当前用户名，用于发送注销消息
        QString username = currentUsername;
        
        // 注销用户
        isLoggedIn = false;
        currentUsername.clear();
        
        // 如果已连接，发送注销消息到服务器
        if (isConnected && !username.isEmpty()) {
            tcpSocket->write(QString("LOGOUT:%1").arg(username).toUtf8());
            appendMessage(QString("发送注销消息: LOGOUT:%1").arg(username), "system");
        }
        
        // 更新UI
        updateUI();
        appendMessage("已注销用户", "warning");
    }
}

void TCPclient::onLoginSuccessful()
{
    // 获取登录信息
    currentUsername = loginDialog->getUsername();
    
    // 在客户端本地验证通过，但服务器验证结果未知
    // 我们暂时将登录状态设为false，等待服务器确认
    isLoggedIn = false;
    
    // 更新UI
    updateUI();
    appendMessage("用户 " + currentUsername + " 已在客户端验证，正在等待服务器确认...", "info");
    
    // 如果已连接，发送登录消息到服务器
    if (isConnected) {
        // 发送登录消息，确保格式与服务器期望的匹配
        QString password = loginDialog->getPassword();
        
        // 尝试多种登录消息格式
        QStringList loginFormats;
        loginFormats << QString("LOGIN:%1:%2")  // 格式1: LOGIN:username:password
                     << QString("%1:%2")       // 格式2: username:password
                     << QString("%1=%2")       // 格式3: username=password
                     << QString("user=%1&password=%2"); // 格式4: user=username&password=password
        
        // 添加调试信息
        qDebug() << "当前用户名:" << currentUsername;
        qDebug() << "密码长度:" << password.length();
        
        // 使用第一种格式
        QString loginMessage = loginFormats[0].arg(currentUsername).arg(password);
        qDebug() << "尝试登录格式1:" << loginMessage;
        
        // 发送登录消息到服务器
        qDebug() << "发送登录消息:" << loginMessage;
        tcpSocket->write(loginMessage.toUtf8());
        tcpSocket->flush(); // 确保数据立即发送
        appendMessage("正在向服务器发送登录请求...", "info");
        ui->infoLabel->setText("正在等待服务器验证登录...");
        
        // 设置登录状态为等待验证
        isLoggedIn = false;
        
        // 如果第一种格式失败，我们将在收到失败响应后尝试其他格式
        // 保存登录格式列表和当前尝试的索引到类成员变量中
        currentLoginFormats = loginFormats;
        currentLoginFormatIndex = 0;
        lastUsername = currentUsername;
        lastPassword = password;
        
        // 不立即同步用户信息，等待登录成功后再同步
    } else {
        // 如果未连接，提示用户先连接服务器
        QMessageBox::warning(this, "未连接", "请先连接到服务器！");
        isLoggedIn = false;
        updateUI();
    }
}

void TCPclient::syncUserInfoWithServer()
{
    // 确保已连接且已登录
    if (!isConnected) {
        appendMessage("未连接到服务器，无法同步用户信息", "warning");
        return;
    }
    
    if (!isLoggedIn) {
        appendMessage("未登录，无法同步用户信息", "warning");
        return;
    }
    
    // 读取本地用户数据文件
    QFile file("users.dat");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        appendMessage("无法打开用户数据文件，同步失败", "error");
        return;
    }
    
    QTextStream in(&file);
    QStringList userInfoList;
    
    // 读取所有用户信息
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (!line.isEmpty()) {
            userInfoList.append(line);
        }
    }
    file.close();
    
    // 构建同步消息
    QString syncMessage = "SYNC_USERS:" + userInfoList.join("||");
    
    // 发送同步消息到服务器
    tcpSocket->write(syncMessage.toUtf8());
    appendMessage("正在同步用户信息到服务器...", "system");
}
