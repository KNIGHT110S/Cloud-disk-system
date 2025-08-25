#ifndef DBOPR_H
#define DBOPR_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QDebug>
#include <QDateTime>
#include <QCryptographicHash>
#include <QFile>
#include <QIODevice>
#include <QTextStream>

class DBopr : public QObject
{
    Q_OBJECT
private:
    // 私有构造函数，防止外部创建实例
    explicit DBopr(QObject *parent = nullptr);
    
    // 禁用拷贝构造函数和赋值操作符
    DBopr(const DBopr&) = delete;
    DBopr& operator=(const DBopr&) = delete;
    
    // 单例实例指针
    static DBopr* instance;
    
    // 数据库连接
    QSqlDatabase db;
    
public:
    // 获取单例实例的静态方法
    static DBopr* getInstance();
    
    // 释放单例实例的静态方法
    static void releaseInstance();
    
    // 连接数据库
    bool connectToDatabase(const QString &dbPath = "");
    
    // 获取默认数据库路径
    QString getDefaultDatabasePath() const;
    
    // 获取当前数据库路径
    QString getDatabasePath() const;
    
    // 初始化数据库表结构
    bool initDatabaseTables();
    
    // 执行SQL查询
    QSqlQuery executeQuery(const QString &queryStr);
    
    // 检查数据库连接状态
    bool isDatabaseConnected() const;
    
    // 关闭数据库连接
    void closeDatabase();
    
    // 文件存储相关方法
    bool saveFileInfo(const QString &fileName, const QString &filePath, qint64 fileSize);
    QSqlQuery getFileInfo(const QString &fileName);
    QSqlQuery getAllFiles();
    
    // 查询usrinfo表中的所有数据
    QSqlQuery queryAllUsrInfo();
    
    // 验证用户登录信息
    bool verifyUserLogin(const QString &username, const QString &password);
    
    // 添加新用户到usrinfo表
    bool addNewUser(const QString &username, const QString &password, const QString &email = "");
    
    // 更新用户登录状态
    bool updateUserLoginStatus(const QString &username, bool isLoggedIn);
    
    // 更新用户最后登录时间
    bool updateUserLastLoginTime(const QString &username);
    
    // 同步用户信息相关方法
    bool syncUserInfo(const QString &username, const QString &hashedPassword);
    bool importUsersFromFile(const QString &filePath);
    bool exportUsersToFile(const QString &filePath);
    
    // 用户信息查询方法
    QSqlQuery searchUsersByUsername(const QString &usernamePattern);
    QSqlQuery getUserLoginHistory(const QString &username);
    
    // 密码处理
    QString hashPassword(const QString &password);
    
    // 获取最后一次错误信息
    QString getLastError() const;

signals:
};

#endif // DBOPR_H
