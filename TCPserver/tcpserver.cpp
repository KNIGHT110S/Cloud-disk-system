/**
 * @file tcpserver.cpp
 * @brief TCP服务器实现文件
 * @details 实现了一个具有现代化UI界面的TCP服务器，支持多客户端连接
 * @author Assistant
 * @date 2024
 */

#include "tcpserver.h"
#include "./ui_tcpserver.h"
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QTime>
#include <QDateTime>
#include <QSqlRecord>
#include <QSqlError>
#include <QFileDialog>

// ==================== UI样式定义 ====================
/**
 * @namespace UIStyles
 * @brief UI样式常量定义命名空间
 * @details 包含所有UI组件的样式定义，统一管理界面外观
 */
namespace UIStyles {
    // 主题色彩
    const QString PRIMARY_COLOR = "#3498db";
    const QString SUCCESS_COLOR = "#28a745";
    const QString DANGER_COLOR = "#dc3545";
    const QString WARNING_COLOR = "#ffc107";
    const QString INFO_COLOR = "#17a2b8";
    const QString SECONDARY_COLOR = "#6c757d";
    
    // 背景色
    const QString LIGHT_BG = "#f8f9fa";
    const QString WHITE_BG = "#ffffff";
    const QString BORDER_COLOR = "#dee2e6";
    
    // 文字色
    const QString TEXT_PRIMARY = "#212529";
    const QString TEXT_SECONDARY = "#495057";
    const QString TEXT_MUTED = "#6c757d";
    
    // 标题样式
    const QString TITLE_STYLE = 
        "QLabel {"
        "    font-size: 1.2em;"
        "    font-weight: bold;"
        "    color: #2c3e50;"
        "    margin-bottom: 0.5em;"
        "    padding: 0.6em 1em;"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #3498db, stop:1 #2980b9);"
        "    color: white;"
        "    border-radius: 8px;"
        "    min-height: 1.5em;"
        "}";
    
    // 配置区域样式
    const QString CONFIG_WIDGET_STYLE = 
        "QWidget {"
        "    background-color: #f8f9fa;"
        "    border: 1px solid #dee2e6;"
        "    border-radius: 8px;"
        "    padding: 1em;"
        "}";
    
    // 样式常量
    const QString LABEL_STYLE = "QLabel { font-weight: bold; color: #495057; }";
    
    const QString STATUS_LABEL_STYLE = 
        "QLabel {"
        "    color: #dc3545;"
        "    font-weight: bold;"
        "    font-size: 0.9em;"
        "    padding: 0.3em 0.7em;"
        "    background-color: #f8d7da;"
        "    border: 1px solid #f5c6cb;"
        "    border-radius: 4px;"
        "}";
    
    // 输入框样式
    const QString INPUT_STYLE = 
        "QLineEdit {"
        "    padding: 0.5em 0.8em;"
        "    border: 2px solid #ced4da;"
        "    border-radius: 6px;"
        "    background-color: #ffffff;"
        "    color: #212529;"
        "    font-size: 1em;"
        "    font-weight: bold;"
        "    min-height: 1.2em;"
        "}"
        "QLineEdit:focus {"
        "    border: 2px solid #007bff;"
        "    background-color: #f8f9fa;"
        "}";
    
    // 按钮基础样式
    const QString BUTTON_BASE_STYLE = 
        "QPushButton {"
        "    color: white;"
        "    border: none;"
        "    padding: 0.8em 1.5em;"
        "    font-size: 1em;"
        "    font-weight: bold;"
        "    border-radius: 8px;"
        "    min-width: 9em;"
        "    min-height: 2.5em;"
        "}"
        "QPushButton:disabled {"
        "    background: #6c757d;"
        "    color: #adb5bd;"
        "}";
    
    // 启动按钮样式
    const QString START_BUTTON_STYLE = BUTTON_BASE_STYLE +
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #28a745, stop:1 #218838);"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #34ce57, stop:1 #28a745);"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #1e7e34, stop:1 #155724);"
        "}";
    
    // 停止按钮样式
    const QString STOP_BUTTON_STYLE = BUTTON_BASE_STYLE +
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #dc3545, stop:1 #c82333);"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #e4606d, stop:1 #dc3545);"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #bd2130, stop:1 #a71e2a);"
        "}";
    
    // 状态区域样式
    const QString STATUS_WIDGET_STYLE = 
        "QWidget {"
        "    background-color: #f8f9fa;"
        "    border: 1px solid #dee2e6;"
        "    border-radius: 8px;"
        "    padding: 0.7em;"
        "}";
    
    // 日志区域样式
    const QString LOG_STYLE = 
        "QTextEdit {"
        "    border: 2px solid #ced4da;"
        "    border-radius: 8px;"
        "    padding: 0.7em;"
        "    font-family: 'Consolas', 'Monaco', monospace;"
        "    font-size: 0.85em;"
        "    background-color: #f8f9fa;"
        "    selection-background-color:rgb(9, 255, 0);"
        "    line-height: 1.4;"
        "}"
        "QScrollBar:vertical {"
        "    border: none;"
        "    background: #f1f3f4;"
        "    width: 0.8em;"
        "    border-radius: 6px;"
        "}"
        "QScrollBar::handle:vertical {"
        "    background: #c1c8cd;"
        "    border-radius: 6px;"
        "    min-height: 1.5em;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "    background: #a8b2b9;"
        "}";
    
    // 主窗口样式
    const QString MAIN_WINDOW_STYLE = 
        "QWidget {"
        "    background-color: #ffffff;"
        "    font-family: 'Microsoft YaHei', 'SimHei', sans-serif;"
        "}";
}

/**
 * @brief TCPserver构造函数
 * @param parent 父窗口指针
 * @details 初始化TCP服务器对象，设置UI界面并加载配置文件
 */
TCPserver::TCPserver(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TCPserver)
    , tcpServer(nullptr)
    , serverPort(8888)
{
    setupUI();      // 初始化用户界面
    loadConfig();   // 加载配置文件
}

/**
 * @brief TCPserver析构函数
 * @details 清理资源，关闭服务器连接
 */
TCPserver::~TCPserver()
{
    if (tcpServer && tcpServer->isListening()) {
        tcpServer->close();
    }
    delete ui;
}

// ==================== UI设置函数 ====================
/**
 * @brief 设置用户界面
 * @details 创建并配置所有UI组件，包括布局、样式和信号槽连接
 */
void TCPserver::setupUI()
{
    setupWindow();
    
    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // 使用字体相关的间距，提高缩放适配性
    QFontMetrics fm(this->font());
    int baseSpacing = fm.height() * 0.8;  // 基于字体高度的间距
    int baseMargin = fm.height() * 1.2;   // 基于字体高度的边距
    
    mainLayout->setSpacing(baseSpacing);
    mainLayout->setContentsMargins(baseMargin, baseMargin, baseMargin, baseMargin);
    
    // 添加各个组件
    mainLayout->addWidget(createTitleWidget());
    mainLayout->addWidget(createConfigWidget());
    mainLayout->addWidget(createButtonWidget());
    mainLayout->addWidget(createStatusWidget());
    mainLayout->addWidget(createLogWidget(), 1);
    mainLayout->addWidget(createQueryResultWidget(), 1);
    
    // 连接信号槽
    connectSignals();
    
    // 设置整体样式
    setStyleSheet(UIStyles::MAIN_WINDOW_STYLE);
}

/**
 * @brief 连接信号槽
 * @details 建立UI组件与相应处理函数之间的信号槽连接
 */
void TCPserver::connectSignals()
{
    connect(startButton, &QPushButton::clicked, this, &TCPserver::startServer);
    connect(stopButton, &QPushButton::clicked, this, &TCPserver::stopServer);
    connect(queryButton, &QPushButton::clicked, this, &TCPserver::queryUsrInfo);
    connect(importButton, &QPushButton::clicked, this, &TCPserver::importUserData);
}

/**
 * @brief 设置窗口属性
 * @details 配置主窗口的标题、最小尺寸和默认大小
 */
void TCPserver::setupWindow()
{
    setWindowTitle("TCP服务器");
    setWindowIcon(QIcon(":/server_icon.svg"));
    setMinimumSize(600, 500);
    resize(800, 600);
    
    // 设置窗口大小策略，使窗口能够更好地自适应大小变化
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

/**
 * @brief 创建标题组件
 * @return QWidget* 标题组件指针
 * @details 创建并配置应用程序标题显示组件
 */
QWidget* TCPserver::createTitleWidget()
{
    QWidget *titleWidget = new QWidget();
    QVBoxLayout *titleLayout = new QVBoxLayout(titleWidget);
    titleLayout->setContentsMargins(0, 0, 0, 0);
    
    QLabel *titleLabel = new QLabel("🌐 TCP_server");
    titleLabel->setStyleSheet(UIStyles::TITLE_STYLE);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    titleLayout->addWidget(titleLabel);
    titleWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    return titleWidget;
}
/**
 * @brief 创建配置区域组件
 * @return QWidget* 配置区域组件指针
 * @details 创建服务器IP地址和端口配置显示区域，包含标签和只读输入框
 */
QWidget* TCPserver::createConfigWidget()
{
    QWidget *configWidget = new QWidget();
    configWidget->setStyleSheet(UIStyles::CONFIG_WIDGET_STYLE);
    configWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    QGridLayout *configLayout = new QGridLayout(configWidget);
    
    // 使用基于字体的间距
    QFontMetrics fm(configWidget->font());
    int spacing = fm.height() * 0.6;
    configLayout->setSpacing(spacing);
    configLayout->setContentsMargins(0, 0, 0, 0);
    
    // IP地址配置
    QLabel *ipLabel = new QLabel("服务器IP地址:");
    ipLabel->setStyleSheet(UIStyles::LABEL_STYLE);
    ipLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    ipLineEdit = new QLineEdit();
    ipLineEdit->setReadOnly(true);
    ipLineEdit->setStyleSheet(UIStyles::INPUT_STYLE);
    ipLineEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 端口配置
    QLabel *portLabel = new QLabel("监听端口:");
    portLabel->setStyleSheet(UIStyles::LABEL_STYLE);
    portLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    portLineEdit = new QLineEdit();
    portLineEdit->setReadOnly(true);
    portLineEdit->setStyleSheet(UIStyles::INPUT_STYLE);
    portLineEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 布局设置
    configLayout->addWidget(ipLabel, 0, 0);
    configLayout->addWidget(ipLineEdit, 0, 1);
    configLayout->addWidget(portLabel, 1, 0);
    configLayout->addWidget(portLineEdit, 1, 1);
    
    return configWidget;
}
/**
 * @brief 创建按钮区域组件
 * @return QWidget* 按钮区域组件指针
 * @details 创建服务器启动和停止控制按钮区域
 */
QWidget* TCPserver::createButtonWidget()
{
    QWidget *buttonWidget = new QWidget();
    buttonWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonWidget);
    
    // 使用基于字体的间距
    QFontMetrics fm(buttonWidget->font());
    int spacing = fm.height() * 0.8;
    buttonLayout->setSpacing(spacing);
    buttonLayout->setContentsMargins(0, 0, 0, 0);
    
    // 启动按钮
    startButton = new QPushButton("🚀 启动服务器");
    startButton->setStyleSheet(UIStyles::START_BUTTON_STYLE);
    startButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 停止按钮
    stopButton = new QPushButton("⏹️ 停止服务器");
    stopButton->setEnabled(false);
    stopButton->setStyleSheet(UIStyles::STOP_BUTTON_STYLE);
    stopButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 查询按钮
    queryButton = new QPushButton("🔍 查询用户信息");
    queryButton->setStyleSheet(
        UIStyles::BUTTON_BASE_STYLE +
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #17a2b8, stop:1 #138496);"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #1fc8e3, stop:1 #17a2b8);"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #117a8b, stop:1 #0c5460);"
        "}"
    );
    queryButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 导入用户数据按钮
    importButton = new QPushButton("📥 导入用户数据");
    importButton->setStyleSheet(
        UIStyles::BUTTON_BASE_STYLE +
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #6c757d, stop:1 #5a6268);"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #828a91, stop:1 #6c757d);"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #545b62, stop:1 #4e555b);"
        "}"
    );
    importButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 布局设置
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(stopButton);
    buttonLayout->addWidget(queryButton);
    buttonLayout->addWidget(importButton);
    buttonLayout->addStretch();
    
    return buttonWidget;
}
    
/**
 * @brief 创建状态区域组件
 * @return QWidget* 状态区域组件指针
 * @details 创建服务器状态显示区域，包含状态图标和状态文本
 */
QWidget* TCPserver::createStatusWidget()
{
    QWidget *statusWidget = new QWidget();
    statusWidget->setStyleSheet(UIStyles::STATUS_WIDGET_STYLE);
    statusWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    QHBoxLayout *statusLayout = new QHBoxLayout(statusWidget);
    
    // 使用基于字体的间距
    QFontMetrics fm(statusWidget->font());
    int spacing = fm.height() * 0.5;
    statusLayout->setSpacing(spacing);
    statusLayout->setContentsMargins(0, 0, 0, 0);
    
    QLabel *statusIcon = new QLabel("🔴");
    statusIcon->setStyleSheet("font-size: 1.3em;");
    statusIcon->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    statusLabel = new QLabel("服务器状态: 未启动");
    statusLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 1em;"
        "    font-weight: bold;"
        "    color: #495057;"
        "}"
    );
    statusLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    statusLayout->addWidget(statusIcon);
    statusLayout->addWidget(statusLabel);
    statusLayout->addStretch();
    
    return statusWidget;
}
    
/**
 * @brief 创建日志区域组件
 * @return QWidget* 日志区域组件指针
 * @details 创建服务器日志显示区域，包含日志标题和只读文本编辑器
 */
QWidget* TCPserver::createLogWidget()
{
    QWidget *logWidget = new QWidget();
    logWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QVBoxLayout *logLayout = new QVBoxLayout(logWidget);
    
    // 使用基于字体的间距
    QFontMetrics fm(logWidget->font());
    int spacing = fm.height() * 0.3;
    logLayout->setSpacing(spacing);
    logLayout->setContentsMargins(0, 0, 0, 0);
    
    // 日志标题
    QLabel *logLabel = new QLabel("📋 服务器日志");
    logLabel->setStyleSheet(UIStyles::TITLE_STYLE);
    logLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 日志文本区域
    logTextEdit = new QTextEdit();
    logTextEdit->setReadOnly(true);
    logTextEdit->setStyleSheet(UIStyles::LOG_STYLE);
    logTextEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    // 布局设置
    logLayout->addWidget(logLabel);
    logLayout->addWidget(logTextEdit);
    
    return logWidget;
}

/**
 * @brief 创建查询结果显示区域
 * @return QWidget* 查询结果区域组件指针
 * @details 创建用于显示数据库查询结果的区域
 */
QWidget* TCPserver::createQueryResultWidget()
{
    QWidget *queryResultWidget = new QWidget();
    QVBoxLayout *queryResultLayout = new QVBoxLayout(queryResultWidget);
    
    // 设置布局策略，使组件能够随窗口大小自适应变化
    queryResultWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    // 使用基于字体的间距
    QFontMetrics fm(queryResultWidget->font());
    int spacing = fm.height() * 0.3;
    queryResultLayout->setSpacing(spacing);
    queryResultLayout->setContentsMargins(0, 0, 0, 0);
    
    // 查询结果标题
    QLabel *queryResultLabel = new QLabel("📊 查询结果");
    queryResultLabel->setStyleSheet(UIStyles::TITLE_STYLE);
    queryResultLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 查询结果文本区域
    queryResultTextEdit = new QTextEdit();
    queryResultTextEdit->setReadOnly(true);
    queryResultTextEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    queryResultTextEdit->setAcceptRichText(true);
    queryResultTextEdit->document()->setDefaultStyleSheet("table {width: 100%; border-collapse: collapse;} th, td {border: 1px solid #dee2e6; padding: 8px;}");
    queryResultTextEdit->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard);
    queryResultTextEdit->setStyleSheet(
        "QTextEdit {"
        "    border: 2px solid #ced4da;"
        "    border-radius: 8px;"
        "    padding: 0.7em;"
        "    font-family: 'Consolas', 'Monaco', monospace;"
        "    font-size: 0.9em;"
        "    font-weight: bold;"
        "    background-color: #ffffff;"
        "    color: #212529;"
        "    selection-background-color: #3498db;"
        "    line-height: 1.5;"
        "}"
        "QScrollBar:vertical {"
        "    border: none;"
        "    background: #f1f3f4;"
        "    width: 0.8em;"
        "    border-radius: 6px;"
        "}"
        "QScrollBar::handle:vertical {"
        "    background: #c1c8cd;"
        "    border-radius: 6px;"
        "    min-height: 1.5em;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "    background: #a8b2b9;"
        "}");
    queryResultTextEdit->setMinimumHeight(150);
    // 设置大小策略，使文本框能够随窗口大小自适应变化
    queryResultTextEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    // 布局设置
    queryResultLayout->addWidget(queryResultLabel);
    queryResultLayout->addWidget(queryResultTextEdit);
    
    return queryResultWidget;
}

/**
 * @brief 加载配置文件
 * @return bool 加载成功返回true，失败返回false
 * @details 从多个可能的路径中查找并加载client.config配置文件，
 *          读取服务器IP地址和端口号配置
 */
bool TCPserver::loadConfig()
{
    // 依次尝试几个常见位置
    QStringList tryPaths;
    tryPaths << (QCoreApplication::applicationDirPath() + "/client.config");                            // 构建输出目录
    tryPaths << (QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("../client.config"));     // 上一级目录
    tryPaths << (QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("../../client.config"));  // 上两级目录(项目根目录常见)
    tryPaths << QDir::current().absoluteFilePath("client.config");                                       // 当前工作目录

    QString foundPath;
    for (const QString &p : tryPaths) {
        QFileInfo fi(p);
        if (fi.exists() && fi.isFile()) {
            foundPath = fi.absoluteFilePath();
            break;
        }
    }

    if (foundPath.isEmpty()) {
        QString errorMsg = QString("❌ [%1] 错误: 未找到配置文件，已尝试以下路径:")
                            .arg(QTime::currentTime().toString("hh:mm:ss"));
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(errorMsg));
        for (const QString &p : tryPaths) {
            logTextEdit->append(QString("<span style='color: #6c757d;'>   - %1</span>").arg(QDir::toNativeSeparators(p)));
        }
        return false;
    }

    QFile configFile(foundPath);
    if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString errorMsg = QString("❌ [%1] 错误: 无法打开配置文件 %2")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(QDir::toNativeSeparators(foundPath));
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(errorMsg));
        return false;
    }

    QTextStream in(&configFile);
    QStringList lines;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) {
            lines.append(line);
        }
    }

    if (lines.size() >= 2) {
        serverIP = lines[0];
        bool ok;
        serverPort = lines[1].toUShort(&ok);
        if (!ok) {
            logTextEdit->append("错误: 端口号格式不正确");
            return false;
        }

        ipLineEdit->setText(serverIP);
        portLineEdit->setText(QString::number(serverPort));

        QString successMsg = QString("✅ [%1] 配置加载成功 (%2): IP=%3, Port=%4")
                                .arg(QTime::currentTime().toString("hh:mm:ss"))
                                .arg(QDir::toNativeSeparators(foundPath))
                                .arg(serverIP)
                                .arg(serverPort);
        logTextEdit->append(QString("<span style='color: #28a745; font-weight: bold;'>%1</span>").arg(successMsg));
        return true;
    } else {
        logTextEdit->append("错误: 配置文件格式不正确(应为两行: 第一行IP，第二行端口)");
        return false;
    }
}

/**
 * @brief 启动TCP服务器
 * @details 创建QTcpServer实例并开始监听指定的IP地址和端口，
 *          更新UI状态并记录日志信息
 */
void TCPserver::startServer()
{
    if (!tcpServer) {
        tcpServer = new QTcpServer(this);
        connect(tcpServer, &QTcpServer::newConnection, this, &TCPserver::newConnection);
    }
    
    QHostAddress address(serverIP);
    if (tcpServer->listen(address, serverPort)) {
        updateServerStatus(QString("服务器已启动，监听 %1:%2").arg(serverIP).arg(serverPort));
        QString successMsg = QString("🚀 [%1] 服务器启动成功，监听地址: %2:%3")
                              .arg(QTime::currentTime().toString("hh:mm:ss"))
                              .arg(serverIP)
                              .arg(serverPort);
        logTextEdit->append(QString("<span style='color: #28a745; font-weight: bold;'>%1</span>").arg(successMsg));
        
        startButton->setEnabled(false);
        stopButton->setEnabled(true);
    } else {
        QString errorMsg = QString("❌ [%1] 服务器启动失败: %2")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(tcpServer->errorString());
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(errorMsg));
        QMessageBox::critical(this, "错误", QString("服务器启动失败: %1").arg(tcpServer->errorString()));
    }
}

/**
 * @brief 停止TCP服务器
 * @details 关闭服务器监听，断开所有客户端连接，
 *          更新UI状态并记录日志信息
 */
void TCPserver::stopServer()
{
    if (tcpServer && tcpServer->isListening()) {
        // 断开所有客户端连接
        for (QTcpSocket *client : clients) {
            client->disconnectFromHost();
        }
        clients.clear();
        
        tcpServer->close();
        updateServerStatus("服务器已停止");
        QString stopMsg = QString("⏹️ [%1] 服务器已停止")
                           .arg(QTime::currentTime().toString("hh:mm:ss"));
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(stopMsg));
        
        startButton->setEnabled(true);
        stopButton->setEnabled(false);
    }
}

/**
 * @brief 处理新的客户端连接
 * @details 接受新的客户端连接，建立信号槽连接，
 *          发送欢迎消息并记录连接日志
 */
void TCPserver::newConnection()
{
    while (tcpServer->hasPendingConnections()) {
        QTcpSocket *clientSocket = tcpServer->nextPendingConnection();
        clients.append(clientSocket);
        
        connect(clientSocket, &QTcpSocket::readyRead, this, &TCPserver::readData);
        connect(clientSocket, &QTcpSocket::disconnected, this, &TCPserver::clientDisconnected);
        
        QString connectMsg = QString("🔗 [%1] 新客户端连接: %2:%3")
                              .arg(QTime::currentTime().toString("hh:mm:ss"))
                              .arg(clientSocket->peerAddress().toString())
                              .arg(clientSocket->peerPort());
        logTextEdit->append(QString("<span style='color: #007bff; font-weight: bold;'>%1</span>").arg(connectMsg));
        
        // 向客户端发送欢迎消息
        QString welcomeMsg = "欢迎连接到TCP服务器!\n";
        clientSocket->write(welcomeMsg.toUtf8());
    }
}

/**
 * @brief 读取客户端发送的数据
 * @details 接收客户端数据，支持文件传输协议和普通消息
 */
void TCPserver::readData()
{
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket*>(sender());
    if (!clientSocket) return;
    
    QByteArray data = clientSocket->readAll();
    
    // 检查是否正在进行文件传输
    if (fileTransfers.contains(clientSocket) && fileTransfers[clientSocket].isReceiving) {
        processFileTransfer(clientSocket, data);
        return;
    }
    
    // 检查是否是文件传输协议
    QString message = QString::fromUtf8(data);
    if (message.startsWith("FILE:")) {
        parseFileHeader(clientSocket, message);
        return;
    }
    
    // 处理用户登录消息
    if (message.startsWith("LOGIN:")) {
        processUserLogin(clientSocket, message);
        return;
    }
    
    // 处理用户注册消息
    if (message.startsWith("REGISTER:")) {
        processUserRegister(clientSocket, message);
        return;
    }
    
    // 处理用户注销消息
    if (message.startsWith("LOGOUT:")) {
        processUserLogout(clientSocket, message);
        return;
    }
    
    // 处理带用户名的文本消息
    if (message.startsWith("TEXT:")) {
        processUserTextMessage(clientSocket, message);
        return;
    }
    
    // 处理用户信息同步消息
    if (message.startsWith("SYNC_USERS:")) {
        processSyncUsers(clientSocket, message);
        return;
    }
    
    // 处理心跳包消息
    if (message.startsWith("HEARTBEAT")) {
        processHeartbeat(clientSocket, message);
        return;
    }
    
    // 普通文本消息处理（兼容旧版本）
    QString dataMsg = QString("📨 [%1] 收到来自 %2:%3 的数据: %4")
                       .arg(QTime::currentTime().toString("hh:mm:ss"))
                       .arg(clientSocket->peerAddress().toString())
                       .arg(clientSocket->peerPort())
                       .arg(message);
    logTextEdit->append(QString("<span style='color: #17a2b8; font-weight: bold;'>%1</span>").arg(dataMsg));
    
    // 回显数据给客户端
    QString response = QString("服务器收到: %1").arg(message);
    clientSocket->write(response.toUtf8());
    
    QString responseMsg = QString("📤 [%1] 向 %2:%3 发送响应: %4")
                           .arg(QTime::currentTime().toString("hh:mm:ss"))
                           .arg(clientSocket->peerAddress().toString())
                           .arg(clientSocket->peerPort())
                           .arg(response);
    logTextEdit->append(QString("<span style='color: #6f42c1; font-weight: bold;'>%1</span>").arg(responseMsg));
}

/**
 * @brief 处理用户信息同步
 * @param clientSocket 客户端套接字
 * @param message 同步消息
 * @details 处理客户端发送的用户信息同步请求，将用户数据保存到服务器数据库
 */
void TCPserver::processSyncUsers(QTcpSocket *clientSocket, const QString &message)
{
    // 提取同步数据
    QString syncData = message.mid(11); // 去掉"SYNC_USERS:"前缀
    QStringList userInfoList = syncData.split("||");
    
    // 获取数据库操作单例
    DBopr *db = DBopr::getInstance();
    
    // 确保连接到数据库
    if (!db->connectToDatabase()) {
        QString errorMsg = QString("数据库连接失败: %1").arg(db->getLastError());
        logTextEdit->append(QString("<span style='color: #dc3545;'>❌ [%1] %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
        
        // 发送同步失败消息给客户端
        clientSocket->write("SYNC_FAILED:数据库连接失败");
        return;
    }
    
    // 记录同步开始
    QString syncStartMsg = QString("🔄 [%1] 开始同步用户数据，来自 %2:%3，共 %4 条记录")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(clientSocket->peerAddress().toString())
                            .arg(clientSocket->peerPort())
                            .arg(userInfoList.size());
    logTextEdit->append(QString("<span style='color: #17a2b8; font-weight: bold;'>%1</span>").arg(syncStartMsg));
    
    // 同步用户数据
    int successCount = 0;
    for (const QString &userInfo : userInfoList) {
        QStringList parts = userInfo.split(":");
        if (parts.size() == 2) {
            QString username = parts[0];
            QString hashedPassword = parts[1];
            
            // 同步到数据库
            if (db->syncUserInfo(username, hashedPassword)) {
                successCount++;
            }
        }
    }
    
    // 记录同步结果
    QString syncResultMsg = QString("✅ [%1] 用户数据同步完成，成功同步 %2/%3 条记录")
                             .arg(QTime::currentTime().toString("hh:mm:ss"))
                             .arg(successCount)
                             .arg(userInfoList.size());
    logTextEdit->append(QString("<span style='color: #28a745; font-weight: bold;'>%1</span>").arg(syncResultMsg));
    
    // 发送同步成功消息给客户端
    QString responseMsg = QString("SYNC_SUCCESS:%1/%2").arg(successCount).arg(userInfoList.size());
    clientSocket->write(responseMsg.toUtf8());
}

/**
 * @brief 处理客户端断开连接
 * @details 清理断开的客户端连接，更新客户端列表并记录日志
 */
void TCPserver::clientDisconnected()
{
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket*>(sender());
    if (!clientSocket) return;
    
    // 清理文件传输状态
    finishFileTransfer(clientSocket);
    
    // 获取客户端IP和端口信息
    QString clientIP = clientSocket->peerAddress().toString();
    quint16 clientPort = clientSocket->peerPort();
    
    QString disconnectMsg = QString("🔌 [%1] 客户端断开连接: %2:%3")
                             .arg(QTime::currentTime().toString("hh:mm:ss"))
                             .arg(clientIP)
                             .arg(clientPort);
    logTextEdit->append(QString("<span style='color: #ffc107; font-weight: bold;'>%1</span>").arg(disconnectMsg));
    
    // 获取数据库操作单例
    DBopr* db = DBopr::getInstance();
    
    // 检查数据库连接状态
    if (db->isDatabaseConnected()) {
        // 检查是否有与此Socket关联的用户
        if (userSocketMap.contains(clientSocket)) {
            QString username = userSocketMap[clientSocket];
            
            // 更新用户登录状态为离线
            if (db->updateUserLoginStatus(username, false)) {
                // 记录用户离线日志
                QString logoutMsg = QString("👋 [%1] 用户 %2 已断开连接，状态已更新为离线 (IP: %3:%4)")
                                   .arg(QTime::currentTime().toString("hh:mm:ss"))
                                   .arg(username)
                                   .arg(clientIP)
                                   .arg(clientPort);
                logTextEdit->append(QString("<span style='color: #dc3545;'>%1</span>").arg(logoutMsg));
            }
            
            // 从映射表中移除此用户
            userSocketMap.remove(clientSocket);
        } else {
            // 记录断开连接的日志
            logTextEdit->append(QString("<span style='color: #ffc107;'>⚠️ [%1] 客户端 %2:%3 断开连接，未找到关联用户</span>")
                                .arg(QTime::currentTime().toString("hh:mm:ss"))
                                .arg(clientIP)
                                .arg(clientPort));
        }
    }
    
    // 从客户端列表中移除并释放资源
    clients.removeOne(clientSocket);
    clientSocket->deleteLater();
}

/**
 * @brief 处理用户登录消息
 * @param clientSocket 客户端套接字
 * @param message 登录消息
 * @details 格式：LOGIN:username:password
 */
void TCPserver::processUserLogin(QTcpSocket *clientSocket, const QString &message)
{
    // 解析登录消息
    QStringList parts = message.split(":");
    if (parts.size() < 3) {
        QString errorMsg = "登录消息格式错误，应为 LOGIN:username:password";
        clientSocket->write(QString("ERROR:%1").arg(errorMsg).toUtf8());
        
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>❌ [%1] 登录失败: %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
        return;
    }
    
    QString username = parts[1];
    QString password = parts[2];
    
    // 获取数据库操作单例
    DBopr* db = DBopr::getInstance();
    
    // 检查数据库连接状态
    if (!db->isDatabaseConnected()) {
        if (!db->connectToDatabase()) {
            QString errorMsg = "数据库连接失败，无法验证用户登录";
            clientSocket->write(QString("ERROR:%1").arg(errorMsg).toUtf8());
            
            logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>❌ [%1] 登录失败: %2</span>")
                                .arg(QTime::currentTime().toString("hh:mm:ss"))
                                .arg(errorMsg));
            return;
        }
    }
    
    // 验证用户登录
    bool loginSuccess = db->verifyUserLogin(username, password);
    
    if (loginSuccess) {
        // 更新用户登录状态
        db->updateUserLoginStatus(username, true);
        
        // 更新用户与Socket的映射关系
        userSocketMap[clientSocket] = username;
        
        // 发送登录成功响应
        clientSocket->write(QString("LOGIN_SUCCESS:%1").arg(username).toUtf8());
        
        // 记录日志
        QString logMsg = QString("👤 [%1] 用户 %2 登录成功 (IP: %3:%4)")
                         .arg(QTime::currentTime().toString("hh:mm:ss"))
                         .arg(username)
                         .arg(clientSocket->peerAddress().toString())
                         .arg(clientSocket->peerPort());
        logTextEdit->append(QString("<span style='color: #28a745; font-weight: bold;'>%1</span>").arg(logMsg));
    } else {
        // 发送登录失败响应
        clientSocket->write(QString("LOGIN_FAILED:用户名或密码错误").toUtf8());
        
        // 记录日志
        QString logMsg = QString("❌ [%1] 用户 %2 登录失败 (IP: %3:%4)")
                         .arg(QTime::currentTime().toString("hh:mm:ss"))
                         .arg(username)
                         .arg(clientSocket->peerAddress().toString())
                         .arg(clientSocket->peerPort());
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(logMsg));
    }
}

/**
 * @brief 处理用户注册消息
 * @param clientSocket 客户端套接字
 * @param message 注册消息
 * @details 格式：REGISTER:username:password:email
 */
void TCPserver::processUserRegister(QTcpSocket *clientSocket, const QString &message)
{
    // 解析注册消息
    QStringList parts = message.split(":");
    if (parts.size() < 3) {
        QString errorMsg = "注册消息格式错误，应为 REGISTER:username:password[:email]";
        clientSocket->write(QString("ERROR:%1").arg(errorMsg).toUtf8());
        
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>❌ [%1] 注册失败: %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
        return;
    }
    
    QString username = parts[1];
    QString password = parts[2];
    QString email = parts.size() > 3 ? parts[3] : "";
    
    // 获取数据库操作单例
    DBopr* db = DBopr::getInstance();
    
    // 获取数据库路径并记录日志
    QString dbPath = "D:/QT project/TCPserver/cloud.db";
    logTextEdit->append(QString("<span style='color: #17a2b8;'>ℹ️ [%1] 注册用户 %2 - 使用数据库: %3</span>")
                        .arg(QTime::currentTime().toString("hh:mm:ss"))
                        .arg(username)
                        .arg(dbPath));
    
    // 确保使用正确的数据库路径
    db->connectToDatabase(dbPath);
    
    // 检查数据库连接状态
    if (!db->isDatabaseConnected()) {
        logTextEdit->append(QString("<span style='color: #ffc107;'>⚠️ [%1] 数据库未连接，尝试连接: %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(dbPath));
        
        if (!db->connectToDatabase()) {
            QString errorMsg = "数据库连接失败，无法注册新用户";
            clientSocket->write(QString("ERROR:%1").arg(errorMsg).toUtf8());
            
            logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>❌ [%1] 注册失败: %2</span>")
                                .arg(QTime::currentTime().toString("hh:mm:ss"))
                                .arg(errorMsg));
            return;
        } else {
            logTextEdit->append(QString("<span style='color: #28a745;'>✅ [%1] 成功连接到数据库</span>")
                                .arg(QTime::currentTime().toString("hh:mm:ss")));
        }
    }
    
    // 添加新用户
    bool registerSuccess = db->addNewUser(username, password, email);
    
    if (registerSuccess) {
        // 发送注册成功响应
        clientSocket->write(QString("REGISTER_SUCCESS:%1").arg(username).toUtf8());
        
        // 记录日志
        QString logMsg = QString("✅ [%1] 新用户 %2 注册成功 (IP: %3:%4)")
                         .arg(QTime::currentTime().toString("hh:mm:ss"))
                         .arg(username)
                         .arg(clientSocket->peerAddress().toString())
                         .arg(clientSocket->peerPort());
        logTextEdit->append(QString("<span style='color: #28a745; font-weight: bold;'>%1</span>").arg(logMsg));
    } else {
        // 发送注册失败响应
        clientSocket->write(QString("REGISTER_FAILED:用户名已存在或注册失败").toUtf8());
        
        // 记录日志
        QString logMsg = QString("❌ [%1] 用户 %2 注册失败 (IP: %3:%4)")
                         .arg(QTime::currentTime().toString("hh:mm:ss"))
                         .arg(username)
                         .arg(clientSocket->peerAddress().toString())
                         .arg(clientSocket->peerPort());
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(logMsg));
    }
}

/**
 * @brief 处理用户注销消息
 * @param clientSocket 客户端套接字
 * @param message 注销消息
 * @details 格式：LOGOUT:username
 */
void TCPserver::processUserLogout(QTcpSocket *clientSocket, const QString &message)
{
    // 解析注销消息
    QStringList parts = message.split(":");
    if (parts.size() < 2) {
        QString errorMsg = "注销消息格式错误，应为 LOGOUT:username";
        clientSocket->write(QString("ERROR:%1").arg(errorMsg).toUtf8());
        
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>❌ [%1] 注销失败: %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
        return;
    }
    
    QString username = parts[1];
    
    // 获取数据库操作单例
    DBopr* db = DBopr::getInstance();
    
    // 检查数据库连接状态
    if (!db->isDatabaseConnected()) {
        if (!db->connectToDatabase()) {
            QString errorMsg = "数据库连接失败，无法更新用户注销状态";
            clientSocket->write(QString("ERROR:%1").arg(errorMsg).toUtf8());
            
            logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>❌ [%1] 注销失败: %2</span>")
                                .arg(QTime::currentTime().toString("hh:mm:ss"))
                                .arg(errorMsg));
            return;
        }
    }
    
    // 更新用户登录状态为注销
    bool logoutSuccess = db->updateUserLoginStatus(username, false);
    
    if (logoutSuccess) {
        // 发送注销成功响应
        clientSocket->write(QString("LOGOUT_SUCCESS:%1").arg(username).toUtf8());
        
        // 从用户Socket映射中移除
        if (userSocketMap.contains(clientSocket) && userSocketMap[clientSocket] == username) {
            userSocketMap.remove(clientSocket);
        }
        
        // 记录日志
        QString logMsg = QString("👋 [%1] 用户 %2 注销成功 (IP: %3:%4)")
                         .arg(QTime::currentTime().toString("hh:mm:ss"))
                         .arg(username)
                         .arg(clientSocket->peerAddress().toString())
                         .arg(clientSocket->peerPort());
        logTextEdit->append(QString("<span style='color: #17a2b8; font-weight: bold;'>%1</span>").arg(logMsg));
    } else {
        // 发送注销失败响应
        clientSocket->write(QString("LOGOUT_FAILED:用户不存在或注销失败").toUtf8());
        
        // 记录日志
        QString logMsg = QString("❌ [%1] 用户 %2 注销失败 (IP: %3:%4)")
                         .arg(QTime::currentTime().toString("hh:mm:ss"))
                         .arg(username)
                         .arg(clientSocket->peerAddress().toString())
                         .arg(clientSocket->peerPort());
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(logMsg));
    }
}

/**
 * @brief 处理用户文本消息
 * @param clientSocket 客户端套接字
 * @param message 文本消息
 * @details 格式：TEXT:username:message
 */
/**
 * @brief 处理心跳包消息
 * @param clientSocket 客户端套接字
 * @param message 心跳包消息
 * @details 格式：HEARTBEAT 或 HEARTBEAT:username
 */
void TCPserver::processHeartbeat(QTcpSocket *clientSocket, const QString &message)
{
    // 解析心跳包消息
    QStringList parts = message.split(":");
    
    // 如果心跳包包含用户名，更新用户在线状态
     if (parts.size() > 1) {
         QString username = parts[1];
         
         // 获取数据库操作单例
         DBopr* db = DBopr::getInstance();
         
         // 检查数据库连接状态
         if (!db->isDatabaseConnected()) {
             if (!db->connectToDatabase()) {
                 qDebug() << "数据库连接失败，无法更新用户在线状态";
                 return;
             }
         }
         
         // 更新用户登录状态为在线
         db->updateUserLoginStatus(username, true);
         
         // 更新用户最后登录时间
         db->updateUserLastLoginTime(username);
         
         // 更新用户与Socket的映射关系
         userSocketMap[clientSocket] = username;
         
         // 记录日志
         QString heartbeatMsg = QString("💓 [%1] 收到用户 %2 的心跳包，已更新在线状态 (IP: %3:%4)")
                              .arg(QTime::currentTime().toString("hh:mm:ss"))
                              .arg(username)
                              .arg(clientSocket->peerAddress().toString())
                              .arg(clientSocket->peerPort());
         logTextEdit->append(QString("<span style='color: #28a745;'>%1</span>").arg(heartbeatMsg));
    }
    
    // 可以选择回复心跳确认（可选）
    // clientSocket->write("HEARTBEAT_ACK");
}

void TCPserver::processUserTextMessage(QTcpSocket *clientSocket, const QString &message)
{
    // 解析文本消息
    QStringList parts = message.split(":", Qt::KeepEmptyParts);
    if (parts.size() < 3) {
        QString errorMsg = "文本消息格式错误，应为 TEXT:username:message";
        clientSocket->write(QString("ERROR:%1").arg(errorMsg).toUtf8());
        
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>❌ [%1] 消息处理失败: %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
        return;
    }
    
    QString username = parts[1];
    // 合并剩余部分作为消息内容（处理消息中可能包含的冒号）
    QString textMessage = parts.mid(2).join(":");
    
    // 记录带用户名的消息
    QString dataMsg = QString("📨 [%1] 收到来自 %2 (%3:%4) 的消息: %5")
                     .arg(QTime::currentTime().toString("hh:mm:ss"))
                     .arg(username)
                     .arg(clientSocket->peerAddress().toString())
                     .arg(clientSocket->peerPort())
                     .arg(textMessage);
    logTextEdit->append(QString("<span style='color: #17a2b8; font-weight: bold;'>%1</span>").arg(dataMsg));
    
    // 回显数据给客户端
    QString response = QString("服务器收到来自 %1 的消息: %2").arg(username).arg(textMessage);
    clientSocket->write(response.toUtf8());
    
    QString responseMsg = QString("📤 [%1] 向 %2 (%3:%4) 发送响应: %5")
                         .arg(QTime::currentTime().toString("hh:mm:ss"))
                         .arg(username)
                         .arg(clientSocket->peerAddress().toString())
                         .arg(clientSocket->peerPort())
                         .arg(response);
    logTextEdit->append(QString("<span style='color: #6f42c1; font-weight: bold;'>%1</span>").arg(responseMsg));
}


/**
 * @brief 查询用户信息
 * @details 从数据库中查询usrinfo表的所有数据并显示在查询结果区域
 */
void TCPserver::queryUsrInfo()
{
    // 清空查询结果显示区域
    queryResultTextEdit->clear();
    
    // 获取数据库操作单例
    DBopr* db = DBopr::getInstance();
    
    // 开始构建HTML内容
    QString htmlContent = "";
    
    // 显示数据库路径
    QString dbPath = db->getDatabasePath();
    htmlContent += QString("<div style='background-color: #f8f9fa; padding: 10px; border-radius: 5px; margin-bottom: 10px;'>"
                                "<b>数据库信息</b><br>"
                                "路径: %1<br>"
                                "状态: %2"
                                "</div>")
                         .arg(dbPath)
                         .arg(db->isDatabaseConnected() ? "<span style='color: #28a745;'>已连接</span>" : "<span style='color: #dc3545;'>未连接</span>");
    
    // 确保使用正确的数据库路径
    db->connectToDatabase(dbPath);
    
    // 检查数据库连接状态
    if (!db->isDatabaseConnected()) {
        htmlContent += "<div style='color: #dc3545; background-color: #f8d7da; padding: 10px; border-radius: 5px;'>"
                                  "<b>错误:</b> 数据库未连接，请检查数据库配置"
                                  "</div>";
        // 尝试连接数据库
        if (db->connectToDatabase()) {
            htmlContent += "<div style='color: #28a745; background-color: #d4edda; padding: 10px; border-radius: 5px;'>"
                                      "<b>成功:</b> 已连接到数据库"
                                      "</div>";
        } else {
            htmlContent += "<div style='color: #dc3545; background-color: #f8d7da; padding: 10px; border-radius: 5px;'>"
                                      "<b>错误:</b> 连接数据库失败"
                                      "</div>";
            queryResultTextEdit->setHtml(htmlContent);
            return;
        }
    }
    
    // 执行查询
    logTextEdit->append(QString("<span style='color: #17a2b8;'>ℹ️ [%1] 开始查询所有用户信息</span>")
                        .arg(QTime::currentTime().toString("hh:mm:ss")));
    
    QSqlQuery query = db->queryAllUsrInfo();
    
    // 检查查询是否成功
    if (query.lastError().isValid()) {
        QString errorMsg = "查询错误: " + query.lastError().text();
        htmlContent += "<div style='color: #dc3545; background-color: #f8d7da; padding: 10px; border-radius: 5px;'>" + errorMsg + "</div>";
        logTextEdit->append(QString("<span style='color: #dc3545;'>❌ [%1] %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
        queryResultTextEdit->setHtml(htmlContent);
        return;
    }
    
    // 检查数据库表是否存在
    QSqlQuery tableQuery;
    tableQuery.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='usrinfo'");
    if (!tableQuery.next()) {
        QString errorMsg = "错误: usrinfo表不存在，尝试初始化数据库表";
        htmlContent += "<div style='color: #ffc107; background-color: #fff3cd; padding: 10px; border-radius: 5px;'>" + errorMsg + "</div>";
        logTextEdit->append(QString("<span style='color: #ffc107;'>⚠️ [%1] %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
        
        // 尝试初始化表结构
        if (db->initDatabaseTables()) {
            htmlContent += "<div style='color: #28a745; background-color: #d4edda; padding: 10px; border-radius: 5px; margin-top: 10px;'>成功创建usrinfo表，请重新查询</div>";
            logTextEdit->append(QString("<span style='color:rgb(31, 175, 65);'>✅ [%1] 成功创建usrinfo表</span>")
                                .arg(QTime::currentTime().toString("hh:mm:ss")));
        } else {
            htmlContent += "<div style='color: #dc3545; background-color: #f8d7da; padding: 10px; border-radius: 5px; margin-top: 10px;'>创建usrinfo表失败</div>";
            logTextEdit->append(QString("<span style='color: #dc3545;'>❌ [%1] 创建usrinfo表失败</span>")
                                .arg(QTime::currentTime().toString("hh:mm:ss")));
        }
        queryResultTextEdit->setHtml(htmlContent);
        return;
    }
    
    // 开始构建HTML表格
    htmlContent = "<table border='1' cellspacing='0' cellpadding='5' style='border-collapse: collapse; width: 100%;'>";
    
    // 添加表头
    htmlContent += "<tr style='background-color: #3498db; color: white;'>";
    for (int i = 0; i < query.record().count(); i++) {
        QString fieldName = query.record().fieldName(i);
        // 将字段名转换为更友好的显示名称
        QString displayName = fieldName;
        if (fieldName == "id") displayName = "ID";
        else if (fieldName == "username") displayName = "用户名";
        else if (fieldName == "password") displayName = "密码哈希";
        else if (fieldName == "email") displayName = "邮箱";
        else if (fieldName == "is_logged_in") displayName = "登录状态";
        else if (fieldName == "last_login_time") displayName = "最后登录时间";
        else if (fieldName == "register_time") displayName = "注册时间";
        
        htmlContent += QString("<th>%1</th>").arg(displayName);
    }
    htmlContent += "</tr>";
    
    // 显示查询结果
    int rowCount = 0;
    while (query.next()) {
        // 设置行背景色（交替行不同颜色）
        QString rowStyle = (rowCount % 2 == 0) ? "background-color: #f8f9fa;" : "background-color: #ffffff;";
        htmlContent += QString("<tr style='%1'>").arg(rowStyle);
        
        for (int i = 0; i < query.record().count(); i++) {
            QString fieldName = query.record().fieldName(i);
            QString value = query.value(i).toString();
            
            // 特殊处理某些字段的显示
            if (fieldName == "is_logged_in") {
                bool isLoggedIn = query.value(i).toBool();
                QString loginStatusStyle = isLoggedIn ? 
                    "color: #28a745; font-weight: bold;" : 
                    "color: #6c757d;";
                QString loginStatusText = isLoggedIn ? "在线" : "离线";
                htmlContent += QString("<td><span style='%1'>%2</span></td>").arg(loginStatusStyle, loginStatusText);
            }
            else if (fieldName == "password") {
                // 隐藏密码哈希的大部分内容，只显示前8个字符
                if (value.length() > 8) {
                    value = value.left(8) + "...";
                }
                htmlContent += QString("<td><code>%1</code></td>").arg(value);
            }
            else if (fieldName == "email" && value.isEmpty()) {
                htmlContent += "<td>-</td>";
            }
            else {
                htmlContent += QString("<td>%1</td>").arg(value);
            }
        }
        
        htmlContent += "</tr>";
        rowCount++;
    }
    
    // 关闭表格
    htmlContent += "</table>";
    
    // 显示统计信息
    htmlContent += "<div style='margin-top: 10px; padding: 5px; border-top: 1px solid #dee2e6;'>";
    htmlContent += QString("共查询到 %1 条记录").arg(rowCount);
    htmlContent += "</div>";
    
    // 将完整的HTML内容设置到文本编辑器中
    queryResultTextEdit->setHtml(htmlContent);
    
    // 记录日志
    QString logMsg = QString("📊 [%1] 执行查询: SELECT * FROM usrinfo，返回 %2 条记录")
                     .arg(QTime::currentTime().toString("hh:mm:ss"))
                     .arg(rowCount);
    logTextEdit->append(QString("<span style='color: #17a2b8; font-weight: bold;'>%1</span>").arg(logMsg));
}

/**
 * @brief 导入用户数据
 * @details 从客户端用户数据文件导入用户信息到服务器数据库
 */
void TCPserver::importUserData()
{
    // 清空查询结果显示区域
    queryResultTextEdit->clear();
    queryResultTextEdit->append("<h3>📥 导入用户数据</h3>");
    
    // 获取数据库操作单例
    DBopr *db = DBopr::getInstance();
    
    // 显示当前数据库路径
    QString dbPath = db->getDatabasePath();
    queryResultTextEdit->append(QString("<div style='background-color: #f8f9fa; padding: 10px; border-radius: 5px; margin-bottom: 10px;'>"
                                "<span style='font-weight: bold;'>当前数据库路径:</span> "
                                "<span style='font-family: monospace; background-color: #e9ecef; padding: 2px 5px; border-radius: 3px;'>%1</span>"
                                "</div>").arg(dbPath));
    
    // 确保连接到正确的数据库路径
    if (!db->connectToDatabase()) {
        QString errorMsg = QString("数据库连接失败: %1").arg(db->getLastError());
        queryResultTextEdit->append(QString("<div style='background-color: #f8d7da; color: #721c24; padding: 10px; border-radius: 5px;'>"
                                    "<span style='font-weight: bold;'>❌ 错误:</span> %1"
                                    "</div>").arg(errorMsg));
        
        logTextEdit->append(QString("<span style='color: #dc3545;'>❌ [%1] %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
        return;
    }
    
    // 使用文件对话框让用户选择用户数据文件
    QString filePath = QFileDialog::getOpenFileName(this, "选择用户数据文件", "", "用户数据文件 (*.dat);;所有文件 (*)");
    
    if (filePath.isEmpty()) {
        queryResultTextEdit->append("<div style='background-color: #fff3cd; color: #856404; padding: 10px; border-radius: 5px;'>"
                                "<span style='font-weight: bold;'>⚠️ 警告:</span> 未选择文件，导入操作已取消"
                                "</div>");
        
        logTextEdit->append(QString("<span style='color: #ffc107;'>⚠️ [%1] 用户取消了文件选择，导入操作已取消</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss")));
        return;
    }
    
    // 显示选择的文件路径
    queryResultTextEdit->append(QString("<div style='background-color: #f8f9fa; padding: 10px; border-radius: 5px; margin-bottom: 10px;'>"
                                "<span style='font-weight: bold;'>选择的文件:</span> "
                                "<span style='font-family: monospace; background-color: #e9ecef; padding: 2px 5px; border-radius: 3px;'>%1</span>"
                                "</div>").arg(filePath));
    
    // 导入用户数据
    if (db->importUsersFromFile(filePath)) {
        queryResultTextEdit->append("<div style='background-color: #d4edda; color: #155724; padding: 10px; border-radius: 5px;'>"
                                  "<span style='font-weight: bold;'>✅ 成功:</span> 用户数据导入成功"
                                  "</div>");
        
        logTextEdit->append(QString("<span style='color: #28a745;'>✅ [%1] 成功从文件 %2 导入用户数据</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(filePath));
        
        // 自动刷新查询结果
        queryUsrInfo();
    } else {
        QString errorMsg = QString("导入用户数据失败: %1").arg(db->getLastError());
        queryResultTextEdit->append(QString("<div style='background-color: #f8d7da; color: #721c24; padding: 10px; border-radius: 5px;'>"
                                    "<span style='font-weight: bold;'>❌ 错误:</span> %1"
                                    "</div>").arg(errorMsg));
        
        logTextEdit->append(QString("<span style='color: #dc3545;'>❌ [%1] %2</span>")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(errorMsg));
    }
}

/**
 * @brief 更新服务器状态显示
 * @param status 状态文本
 * @details 更新状态标签文本和图标，根据状态内容设置相应的颜色和图标
 */
void TCPserver::updateServerStatus(const QString &status)
{
    statusLabel->setText(QString("服务器状态: %1").arg(status));
    
    // 查找状态图标标签并更新
    QWidget *statusWidget = statusLabel->parentWidget();
    if (statusWidget) {
        QHBoxLayout *layout = qobject_cast<QHBoxLayout*>(statusWidget->layout());
        if (layout && layout->count() > 0) {
            QLabel *iconLabel = qobject_cast<QLabel*>(layout->itemAt(0)->widget());
            if (iconLabel) {
                if (status.contains("已启动") || status.contains("监听")) {
                    iconLabel->setText("🟢");
                    statusLabel->setStyleSheet(
                        "QLabel {"
                        "    font-size: 16px;"
                        "    font-weight: bold;"
                        "    color: #28a745;"
                        "}"
                    );
                } else if (status.contains("已停止") || status.contains("未启动")) {
                    iconLabel->setText("🔴");
                    statusLabel->setStyleSheet(
                        "QLabel {"
                        "    font-size: 16px;"
                        "    font-weight: bold;"
                        "    color: #dc3545;"
                        "}"
                    );
                } else {
                    iconLabel->setText("🟡");
                    statusLabel->setStyleSheet(
                        "QLabel {"
                        "    font-size: 16px;"
                        "    font-weight: bold;"
                        "    color: #ffc107;"
                        "}"
                    );
                }
            }
        }
    }
}

/**
 * @brief 解析文件传输头信息
 * @param clientSocket 客户端套接字
 * @param header 文件头信息
 * @details 解析文件传输协议头，初始化文件传输状态
 */
void TCPserver::parseFileHeader(QTcpSocket *clientSocket, const QString &header)
{
    // 协议格式: FILE:filename:filesize
    QStringList parts = header.split(":");
    if (parts.size() != 3) {
        QString errorMsg = QString("❌ [%1] 文件传输协议格式错误: %2")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(header);
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(errorMsg));
        return;
    }
    
    QString fileName = parts[1];
    bool ok;
    qint64 fileSize = parts[2].toLongLong(&ok);
    
    if (!ok || fileSize <= 0) {
        QString errorMsg = QString("❌ [%1] 文件大小格式错误: %2")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(parts[2]);
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(errorMsg));
        return;
    }
    
    // 初始化文件传输状态
    FileTransferInfo transferInfo;
    transferInfo.fileName = fileName;
    transferInfo.fileSize = fileSize;
    transferInfo.receivedSize = 0;
    transferInfo.isReceiving = true;
    
    // 创建接收文件
    QString receivePath = QCoreApplication::applicationDirPath() + "/received_" + fileName;
    transferInfo.file = new QFile(receivePath);
    
    if (!transferInfo.file->open(QIODevice::WriteOnly)) {
        QString errorMsg = QString("❌ [%1] 无法创建接收文件: %2")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(receivePath);
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(errorMsg));
        delete transferInfo.file;
        return;
    }
    
    fileTransfers[clientSocket] = transferInfo;
    
    QString startMsg = QString("📁 [%1] 开始接收文件: %2 (大小: %3 字节)")
                        .arg(QTime::currentTime().toString("hh:mm:ss"))
                        .arg(fileName)
                        .arg(fileSize);
    logTextEdit->append(QString("<span style='color: #17a2b8; font-weight: bold;'>%1</span>").arg(startMsg));
    
    // 发送确认消息
    QString ackMsg = "FILE_ACK:READY";
    clientSocket->write(ackMsg.toUtf8());
}

/**
 * @brief 处理文件传输数据
 * @param clientSocket 客户端套接字
 * @param data 接收到的数据
 * @details 处理文件传输过程中的数据接收和写入
 */
void TCPserver::processFileTransfer(QTcpSocket *clientSocket, const QByteArray &data)
{
    if (!fileTransfers.contains(clientSocket)) {
        return;
    }
    
    FileTransferInfo &transferInfo = fileTransfers[clientSocket];
    
    // 写入数据到文件
    qint64 bytesWritten = transferInfo.file->write(data);
    if (bytesWritten == -1) {
        QString errorMsg = QString("❌ [%1] 文件写入错误: %2")
                            .arg(QTime::currentTime().toString("hh:mm:ss"))
                            .arg(transferInfo.file->errorString());
        logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(errorMsg));
        
        // 清理传输状态
        transferInfo.file->close();
        delete transferInfo.file;
        fileTransfers.remove(clientSocket);
        return;
    }
    
    transferInfo.receivedSize += bytesWritten;
    
    // 计算进度
    double progress = (double)transferInfo.receivedSize / transferInfo.fileSize * 100.0;
    
    QString progressMsg = QString("📊 [%1] 文件传输进度: %2 (%3/%4 字节, %.1f%%)")
                           .arg(QTime::currentTime().toString("hh:mm:ss"))
                           .arg(transferInfo.fileName)
                           .arg(transferInfo.receivedSize)
                           .arg(transferInfo.fileSize)
                           .arg(progress);
    logTextEdit->append(QString("<span style='color: #6f42c1; font-weight: bold;'>%1</span>").arg(progressMsg));
    
    // 检查是否传输完成
    if (transferInfo.receivedSize >= transferInfo.fileSize) {
        transferInfo.file->close();
        
        // 获取文件路径
        QString filePath = transferInfo.file->fileName();
        
        // 保存文件信息到数据库
        DBopr *db = DBopr::getInstance();
        if (db->connectToDatabase()) {
            bool saved = db->saveFileInfo(transferInfo.fileName, filePath, transferInfo.fileSize);
            if (saved) {
                QString dbMsg = QString("💾 [%1] 文件信息已保存到数据库: %2")
                                .arg(QTime::currentTime().toString("hh:mm:ss"))
                                .arg(transferInfo.fileName);
                logTextEdit->append(QString("<span style='color: #17a2b8; font-weight: bold;'>%1</span>").arg(dbMsg));
            } else {
                QString errorMsg = QString("❌ [%1] 文件信息保存到数据库失败: %2")
                                   .arg(QTime::currentTime().toString("hh:mm:ss"))
                                   .arg(db->getLastError());
                logTextEdit->append(QString("<span style='color: #dc3545; font-weight: bold;'>%1</span>").arg(errorMsg));
            }
        }
        
        QString completeMsg = QString("✅ [%1] 文件接收完成: %2")
                               .arg(QTime::currentTime().toString("hh:mm:ss"))
                               .arg(transferInfo.fileName);
        logTextEdit->append(QString("<span style='color: #28a745; font-weight: bold;'>%1</span>").arg(completeMsg));
        
        // 发送完成确认
        QString completeAck = "FILE_COMPLETE:SUCCESS";
        clientSocket->write(completeAck.toUtf8());
        
        // 清理传输状态
        delete transferInfo.file;
        fileTransfers.remove(clientSocket);
    }
}

/**
 * @brief 客户端断开连接时清理文件传输状态
 * @param clientSocket 断开连接的客户端套接字
 * @details 当客户端断开连接时，清理相关的文件传输状态和资源
 */
void TCPserver::finishFileTransfer(QTcpSocket *clientSocket)
{
    if (fileTransfers.contains(clientSocket)) {
        FileTransferInfo &transferInfo = fileTransfers[clientSocket];
        
        if (transferInfo.file) {
            transferInfo.file->close();
            delete transferInfo.file;
        }
        
        QString cleanupMsg = QString("🧹 [%1] 清理文件传输状态: %2")
                              .arg(QTime::currentTime().toString("hh:mm:ss"))
                              .arg(transferInfo.fileName);
        logTextEdit->append(QString("<span style='color: #6c757d; font-weight: bold;'>%1</span>").arg(cleanupMsg));
        
        fileTransfers.remove(clientSocket);
    }
}
