#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QCryptographicHash>

// 用户数据文件路径
#define USER_DATA_FILE "users.dat"

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();
    
    // 获取当前登录的用户名
    QString getUsername() const;
    
    // 获取当前登录的密码
    QString getPassword() const;
    
    // 检查是否已登录
    bool isLoggedIn() const;
    
    // 注销当前用户
    void logout();

private slots:
    void on_loginButton_clicked();
    void on_registerButton_clicked();
    void on_switchToRegisterButton_clicked();
    void on_switchToLoginButton_clicked();
    void onShowPasswordToggled(bool checked);

private:
    Ui::LoginDialog *ui;
    QString m_username; // 当前登录的用户名
    QString m_password; // 当前登录的密码
    bool m_isLoggedIn; // 登录状态
    
    // 密码加密
    QString hashPassword(const QString &password);
    
    // 验证登录
    bool validateLogin(const QString &username, const QString &password);
    
    // 注册用户
    bool registerUser(const QString &username, const QString &password);
    
    // 检查用户是否存在
    bool userExists(const QString &username);
    
    // 切换UI模式（登录/注册）
    void switchUIMode(bool loginMode);
};

#endif // LOGINDIALOG_H