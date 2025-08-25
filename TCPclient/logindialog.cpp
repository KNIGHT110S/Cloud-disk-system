#include "logindialog.h"
#include "ui_logindialog.h"

LoginDialog::LoginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginDialog),
    m_isLoggedIn(false),
    m_password("")
{
    ui->setupUi(this);
    
    // 默认显示登录页面
    ui->stackedWidget->setCurrentIndex(0);
    
    // 设置窗口属性
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setModal(true);
    
    // 连接显示密码复选框的信号和槽
    connect(ui->showPasswordCheckBox, &QCheckBox::toggled, this, &LoginDialog::onShowPasswordToggled);
    connect(ui->showRegisterPasswordCheckBox, &QCheckBox::toggled, this, &LoginDialog::onShowPasswordToggled);
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

QString LoginDialog::getUsername() const
{
    return m_username;
}

QString LoginDialog::getPassword() const
{
    return m_password;
}

bool LoginDialog::isLoggedIn() const
{
    return m_isLoggedIn;
}

void LoginDialog::logout()
{
    m_username.clear();
    m_password.clear(); // 清除密码
    m_isLoggedIn = false;
    
    // 清空输入框
    ui->usernameLineEdit->clear();
    ui->passwordLineEdit->clear();
    ui->newUsernameLineEdit->clear();
    ui->newPasswordLineEdit->clear();
    
    // 重置显示密码复选框
    ui->showPasswordCheckBox->setChecked(false);
    ui->showRegisterPasswordCheckBox->setChecked(false);
}

void LoginDialog::onShowPasswordToggled(bool checked)
{
    // 获取发送信号的对象
    QCheckBox *checkBox = qobject_cast<QCheckBox*>(sender());
    
    if (checkBox == ui->showPasswordCheckBox) {
        // 登录页面密码显示切换
        ui->passwordLineEdit->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
    } else if (checkBox == ui->showRegisterPasswordCheckBox) {
        // 注册页面密码显示切换
        ui->newPasswordLineEdit->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
        ui->confirmPasswordLineEdit->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
    }
    
    // 切换到登录页面
    switchUIMode(true);
    
    // 显示对话框
    show();
}

void LoginDialog::on_loginButton_clicked()
{
    QString username = ui->usernameLineEdit->text().trimmed();
    QString password = ui->passwordLineEdit->text();
    
    // 验证输入
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "用户名和密码不能为空！");
        return;
    }
    
    // 验证登录
    if (validateLogin(username, password)) {
        m_username = username;
        m_password = password; // 保存密码，用于构造登录消息
        m_isLoggedIn = true;
        QMessageBox::information(this, "登录成功", "欢迎回来，" + username + "！");
        accept(); // 关闭对话框并返回Accepted
    } else {
        QMessageBox::critical(this, "登录失败", "用户名或密码错误！");
        ui->passwordLineEdit->clear();
        ui->passwordLineEdit->setFocus();
    }
}

void LoginDialog::on_registerButton_clicked()
{
    QString username = ui->newUsernameLineEdit->text().trimmed();
    QString password = ui->newPasswordLineEdit->text();
    QString confirmPassword = ui->confirmPasswordLineEdit->text();
    
    // 验证输入
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "用户名和密码不能为空！");
        return;
    }
    
    if (password != confirmPassword) {
        QMessageBox::warning(this, "输入错误", "两次输入的密码不一致！");
        ui->confirmPasswordLineEdit->clear();
        ui->confirmPasswordLineEdit->setFocus();
        return;
    }
    
    // 注册用户
    if (registerUser(username, password)) {
        QMessageBox::information(this, "注册成功", "用户注册成功，请登录！");
        
        // 切换到登录页面并填充用户名
        switchUIMode(true);
        ui->usernameLineEdit->setText(username);
        ui->passwordLineEdit->setFocus();
    } else {
        QMessageBox::critical(this, "注册失败", "用户名已存在或注册过程中出现错误！");
    }
}

void LoginDialog::on_switchToRegisterButton_clicked()
{
    switchUIMode(false); // 切换到注册页面
}

void LoginDialog::on_switchToLoginButton_clicked()
{
    switchUIMode(true); // 切换到登录页面
}

QString LoginDialog::hashPassword(const QString &password)
{
    // 使用SHA-256加密密码
    QByteArray passwordBytes = password.toUtf8();
    QByteArray hashedBytes = QCryptographicHash::hash(passwordBytes, QCryptographicHash::Sha256);
    return QString(hashedBytes.toHex());
}

bool LoginDialog::validateLogin(const QString &username, const QString &password)
{
    QFile file(USER_DATA_FILE);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false; // 文件打开失败
    }
    
    QTextStream in(&file);
    QString hashedPassword = hashPassword(password);
    
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(':');
        
        if (parts.size() == 2 && parts[0] == username && parts[1] == hashedPassword) {
            file.close();
            return true; // 找到匹配的用户名和密码
        }
    }
    
    file.close();
    return false; // 未找到匹配
}

bool LoginDialog::registerUser(const QString &username, const QString &password)
{
    // 检查用户名是否已存在
    if (userExists(username)) {
        return false;
    }
    
    QFile file(USER_DATA_FILE);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        return false; // 文件打开失败
    }
    
    QTextStream out(&file);
    QString hashedPassword = hashPassword(password);
    
    // 写入格式：username:hashedPassword
    out << username << ":" << hashedPassword << "\n";
    
    file.close();
    return true;
}

bool LoginDialog::userExists(const QString &username)
{
    QFile file(USER_DATA_FILE);
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false; // 文件不存在或打开失败，视为用户不存在
    }
    
    QTextStream in(&file);
    
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(':');
        
        if (parts.size() >= 1 && parts[0] == username) {
            file.close();
            return true; // 找到匹配的用户名
        }
    }
    
    file.close();
    return false; // 未找到匹配
}

void LoginDialog::switchUIMode(bool loginMode)
{
    // true为登录模式，false为注册模式
    ui->stackedWidget->setCurrentIndex(loginMode ? 0 : 1);
    setWindowTitle(loginMode ? "用户登录" : "用户注册");
}