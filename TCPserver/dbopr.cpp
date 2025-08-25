#include "dbopr.h"
#include <QCoreApplication>
#include <QDir>

// 初始化静态成员变量
DBopr* DBopr::instance = nullptr;

DBopr::DBopr(QObject *parent)
    : QObject{parent}
{
    // 私有构造函数实现
     // 注册数据库驱动
    db = QSqlDatabase::addDatabase("QSQLITE");
}

DBopr* DBopr::getInstance()
{
    // 如果实例不存在，创建一个新实例
    if (instance == nullptr) {
        instance = new DBopr();
    }
    return instance;
}

void DBopr::releaseInstance()
{
    // 释放实例并设置指针为nullptr
    if (instance != nullptr) {
        // 确保关闭数据库连接
        instance->closeDatabase();
        delete instance;
        instance = nullptr;
    }
}

QString DBopr::getDefaultDatabasePath() const
{
    // 使用指定路径的cloud.db文件
    // 确保数据库文件位于项目根目录
    return "D:/QT project/TCPserver/cloud.db";
}

bool DBopr::connectToDatabase(const QString &dbPath)
{
    // 设置数据库路径，如果未指定则使用默认路径
    QString actualPath = dbPath.isEmpty() ? getDefaultDatabasePath() : dbPath;
    db.setDatabaseName(actualPath);
    
    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "无法连接到数据库:" << db.lastError().text();
        return false;
    }
    
    qDebug() << "成功连接到数据库:" << actualPath;
    
    // 初始化数据库表结构
    if (!initDatabaseTables()) {
        qDebug() << "初始化数据库表结构失败";
        return false;
    }
    
    return true;
}

bool DBopr::initDatabaseTables()
{
    // 检查并创建usrinfo表
    QSqlQuery query;
    QString createTableSQL = 
        "CREATE TABLE IF NOT EXISTS usrinfo ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "username TEXT NOT NULL UNIQUE,"
        "password TEXT NOT NULL,"
        "email TEXT,"
        "is_logged_in INTEGER DEFAULT 0,"
        "last_login_time TEXT,"
        "register_time TEXT DEFAULT (datetime('now', 'localtime'))"
        ");";
    
    if (!query.exec(createTableSQL)) {
        qDebug() << "创建usrinfo表失败:" << query.lastError().text();
        return false;
    }
    
    // 创建文件存储表
    QString createFileTableSQL = 
        "CREATE TABLE IF NOT EXISTS filestore ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "filename TEXT NOT NULL,"
        "filepath TEXT NOT NULL,"
        "filesize INTEGER,"
        "filetype TEXT,"
        "owner TEXT,"
        "upload_time TEXT DEFAULT (datetime('now', 'localtime')),"
        "is_public INTEGER DEFAULT 0,"
        "FOREIGN KEY (owner) REFERENCES usrinfo(username)"
        ");";
        
    if (!query.exec(createFileTableSQL)) {
        qDebug() << "创建filestore表失败:" << query.lastError().text();
        return false;
    }
    
    qDebug() << "成功初始化数据库表结构";
    return true;
}

QSqlQuery DBopr::executeQuery(const QString &queryStr)
{
    QSqlQuery query;
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法执行查询";
        return query;
    }
    
    if (!query.exec(queryStr)) {
        qDebug() << "查询执行失败:" << query.lastError().text();
    }
    
    return query;
}

QString DBopr::getLastError() const
{
    if (db.isOpen()) {
        return db.lastError().text();
    }
    return "数据库未连接";
}

QString DBopr::getDatabasePath() const
{
    return db.databaseName();
}

bool DBopr::isDatabaseConnected() const
{
    return db.isOpen();
}

void DBopr::closeDatabase()
{
    if (db.isOpen()) {
        db.close();
        qDebug() << "数据库连接已关闭";
    }
}

/**
 * @brief 保存文件信息到数据库
 * @param fileName 文件名
 * @param filePath 文件路径
 * @param fileSize 文件大小
 * @return 是否保存成功
 */
bool DBopr::saveFileInfo(const QString &fileName, const QString &filePath, qint64 fileSize)
{
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法保存文件信息";
        return false;
    }
    
    // 提取文件类型
    QString fileType = "unknown";
    int dotIndex = fileName.lastIndexOf('.');
    if (dotIndex != -1 && dotIndex < fileName.length() - 1) {
        fileType = fileName.mid(dotIndex + 1).toLower();
    }
    
    QSqlQuery query;
    query.prepare("INSERT INTO filestore (filename, filepath, filesize, filetype, is_public) "
                 "VALUES (:filename, :filepath, :filesize, :filetype, :is_public)");
    query.bindValue(":filename", fileName);
    query.bindValue(":filepath", filePath);
    query.bindValue(":filesize", fileSize);
    query.bindValue(":filetype", fileType);
    query.bindValue(":is_public", 1); // 默认公开
    
    if (!query.exec()) {
        qDebug() << "保存文件信息失败:" << query.lastError().text();
        return false;
    }
    
    return true;
}

/**
 * @brief 获取指定文件名的文件信息
 * @param fileName 文件名
 * @return 查询结果
 */
QSqlQuery DBopr::getFileInfo(const QString &fileName)
{
    QSqlQuery query;
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法获取文件信息";
        return query;
    }
    
    query.prepare("SELECT * FROM filestore WHERE filename = :filename");
    query.bindValue(":filename", fileName);
    
    if (!query.exec()) {
        qDebug() << "获取文件信息失败:" << query.lastError().text();
    }
    
    return query;
}

/**
 * @brief 获取所有文件信息
 * @return 查询结果
 */
QSqlQuery DBopr::getAllFiles()
{
    QSqlQuery query;
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法获取文件列表";
        return query;
    }
    
    if (!query.exec("SELECT * FROM filestore ORDER BY upload_time DESC")) {
        qDebug() << "获取文件列表失败:" << query.lastError().text();
    }
    
    return query;
}

// closeDatabase函数已在上方定义

QSqlQuery DBopr::queryAllUsrInfo()
{
    // 执行查询usrinfo表中所有数据的SQL语句
    return executeQuery("SELECT * FROM usrinfo");
}

bool DBopr::verifyUserLogin(const QString &username, const QString &password)
{
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法验证用户登录";
        return false;
    }
    
    // 准备查询语句，验证用户名和密码
    QSqlQuery query;
    query.prepare("SELECT * FROM usrinfo WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(password); // 注意：实际应用中应该使用加密后的密码
    
    if (!query.exec()) {
        qDebug() << "验证用户登录失败:" << query.lastError().text();
        return false;
    }
    
    // 如果查询结果有记录，则验证成功
    return query.next();
}

bool DBopr::addNewUser(const QString &username, const QString &password, const QString &email)
{
    qDebug() << "尝试添加新用户:" << username << "到数据库:" << db.databaseName();
    
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法添加新用户";
        return false;
    }
    
    // 确保usrinfo表存在
    if (!initDatabaseTables()) {
        qDebug() << "初始化数据库表结构失败，无法添加新用户";
        return false;
    }
    
    // 检查用户名是否已存在
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT * FROM usrinfo WHERE username = ?");
    checkQuery.addBindValue(username);
    
    if (!checkQuery.exec()) {
        qDebug() << "检查用户名是否存在失败:" << checkQuery.lastError().text();
        return false;
    }
    
    if (checkQuery.next()) {
        qDebug() << "用户名已存在，无法添加新用户";
        return false;
    }
    
    // 准备插入语句，添加新用户
    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO usrinfo (username, password, email, is_logged_in) VALUES (?, ?, ?, 0)");
    insertQuery.addBindValue(username);
    insertQuery.addBindValue(password); // 注意：实际应用中应该存储加密后的密码
    insertQuery.addBindValue(email);
    
    if (!insertQuery.exec()) {
        qDebug() << "添加新用户失败:" << insertQuery.lastError().text();
        qDebug() << "SQL错误:" << insertQuery.lastError().databaseText();
        qDebug() << "驱动错误:" << insertQuery.lastError().driverText();
        return false;
    }
    
    // 验证用户是否成功添加
    QSqlQuery verifyQuery;
    verifyQuery.prepare("SELECT * FROM usrinfo WHERE username = ?");
    verifyQuery.addBindValue(username);
    
    if (verifyQuery.exec() && verifyQuery.next()) {
        qDebug() << "成功添加新用户:" << username << "ID:" << verifyQuery.value(0).toString();
        return true;
    } else {
        qDebug() << "添加用户后验证失败:" << verifyQuery.lastError().text();
        return false;
    }
}

bool DBopr::updateUserLoginStatus(const QString &username, bool isLoggedIn)
{
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法更新用户登录状态";
        return false;
    }
    
    // 准备更新语句，更新用户登录状态
    QSqlQuery updateQuery;
    updateQuery.prepare("UPDATE usrinfo SET is_logged_in = ? WHERE username = ?");
    updateQuery.addBindValue(isLoggedIn ? 1 : 0);
    updateQuery.addBindValue(username);
    
    if (!updateQuery.exec()) {
        qDebug() << "更新用户登录状态失败:" << updateQuery.lastError().text();
        return false;
    }
    
    // 如果是登录状态，更新最后登录时间
    if (isLoggedIn) {
        updateUserLastLoginTime(username);
    }
    
    qDebug() << "成功更新用户" << username << "的登录状态为" << (isLoggedIn ? "已登录" : "已注销");
    return true;
}

bool DBopr::updateUserLastLoginTime(const QString &username)
{
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法更新用户最后登录时间";
        return false;
    }
    
    QSqlQuery query;
    query.prepare("UPDATE usrinfo SET last_login_time = datetime('now', 'localtime') WHERE username = ?");
    query.addBindValue(username);
    
    if (!query.exec()) {
        qDebug() << "更新用户最后登录时间失败:" << query.lastError().text();
        return false;
    }
    
    return query.numRowsAffected() > 0;
}

QString DBopr::hashPassword(const QString &password)
{
    // 使用SHA-256加密密码
    QByteArray passwordBytes = password.toUtf8();
    QByteArray hashedBytes = QCryptographicHash::hash(passwordBytes, QCryptographicHash::Sha256);
    return QString(hashedBytes.toHex());
}

bool DBopr::syncUserInfo(const QString &username, const QString &hashedPassword)
{
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法同步用户信息";
        return false;
    }
    
    // 检查用户是否已存在
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT * FROM usrinfo WHERE username = ?");
    checkQuery.addBindValue(username);
    
    if (!checkQuery.exec()) {
        qDebug() << "检查用户是否存在失败:" << checkQuery.lastError().text();
        return false;
    }
    
    if (checkQuery.next()) {
        // 用户已存在，更新密码
        QSqlQuery updateQuery;
        updateQuery.prepare("UPDATE usrinfo SET password = ? WHERE username = ?");
        updateQuery.addBindValue(hashedPassword);
        updateQuery.addBindValue(username);
        
        if (!updateQuery.exec()) {
            qDebug() << "更新用户密码失败:" << updateQuery.lastError().text();
            return false;
        }
        
        qDebug() << "成功更新用户" << username << "的密码";
        return true;
    } else {
        // 用户不存在，添加新用户
        QSqlQuery insertQuery;
        insertQuery.prepare("INSERT INTO usrinfo (username, password, is_logged_in, register_time) VALUES (?, ?, 0, datetime('now', 'localtime'))");
        insertQuery.addBindValue(username);
        insertQuery.addBindValue(hashedPassword);
        
        if (!insertQuery.exec()) {
            qDebug() << "添加新用户失败:" << insertQuery.lastError().text();
            return false;
        }
        
        qDebug() << "成功添加新用户:" << username;
        return true;
    }
}

bool DBopr::importUsersFromFile(const QString &filePath)
{
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法导入用户信息";
        return false;
    }
    
    QFile file(filePath);
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开用户数据文件:" << filePath;
        return false;
    }
    
    QTextStream in(&file);
    int successCount = 0;
    int failCount = 0;
    
    // 开始事务，提高导入效率
    db.transaction();
    
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(':');
        
        if (parts.size() == 2) {
            QString username = parts[0];
            QString hashedPassword = parts[1];
            
            if (syncUserInfo(username, hashedPassword)) {
                successCount++;
            } else {
                failCount++;
            }
        }
    }
    
    file.close();
    
    // 提交事务
    if (!db.commit()) {
        qDebug() << "提交事务失败:" << db.lastError().text();
        db.rollback();
        return false;
    }
    
    qDebug() << "导入用户信息完成: 成功" << successCount << "条, 失败" << failCount << "条";
    return successCount > 0;
}

bool DBopr::exportUsersToFile(const QString &filePath)
{
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法导出用户信息";
        return false;
    }
    
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "无法创建用户数据文件:" << filePath;
        return false;
    }
    
    QTextStream out(&file);
    QSqlQuery query = executeQuery("SELECT username, password FROM usrinfo");
    int count = 0;
    
    while (query.next()) {
        QString username = query.value(0).toString();
        QString hashedPassword = query.value(1).toString();
        
        out << username << ":" << hashedPassword << "\n";
        count++;
    }
    
    file.close();
    qDebug() << "导出用户信息完成: 共" << count << "条记录";
    return count > 0;
}

QSqlQuery DBopr::searchUsersByUsername(const QString &usernamePattern)
{
    QSqlQuery query;
    
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法搜索用户";
        return query;
    }
    
    // 使用LIKE操作符进行模糊搜索
    query.prepare("SELECT id, username, email, is_logged_in, last_login_time, register_time FROM usrinfo WHERE username LIKE ? ORDER BY username");
    query.addBindValue("%" + usernamePattern + "%");
    
    if (!query.exec()) {
        qDebug() << "搜索用户失败:" << query.lastError().text();
    }
    
    return query;
}

QSqlQuery DBopr::getUserLoginHistory(const QString &username)
{
    QSqlQuery query;
    
    if (!isDatabaseConnected()) {
        qDebug() << "数据库未连接，无法获取用户登录历史";
        return query;
    }
    
    // 这里假设我们有一个login_history表来记录登录历史
    // 如果没有这个表，我们可以创建它
    query.exec("CREATE TABLE IF NOT EXISTS login_history ("
              "id INTEGER PRIMARY KEY AUTOINCREMENT,"
              "username TEXT NOT NULL,"
              "login_time TEXT DEFAULT (datetime('now', 'localtime')),"
              "ip_address TEXT,"
              "status TEXT"
              ");");
    
    // 查询用户的登录历史
    query.prepare("SELECT login_time, ip_address, status FROM login_history WHERE username = ? ORDER BY login_time DESC LIMIT 10");
    query.addBindValue(username);
    
    if (!query.exec()) {
        qDebug() << "获取用户登录历史失败:" << query.lastError().text();
    }
    
    return query;
}

// saveFileInfo、getFileInfo和getAllFiles函数已在上方定义
