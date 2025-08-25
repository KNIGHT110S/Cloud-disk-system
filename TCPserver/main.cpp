#include "tcpserver.h"
#include "dbopr.h"

#include <QApplication>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // 初始化数据库
    DBopr* db = DBopr::getInstance();
    QString dbPath = "D:/QT project/TCPserver/cloud.db";
    qDebug() << "尝试连接到数据库:" << dbPath;
    
    bool connected = db->connectToDatabase(dbPath);
    if (!connected) {
        qDebug() << "警告: 无法连接到数据库，程序将继续运行但数据库功能可能不可用";
    } else {
        qDebug() << "成功连接到数据库:" << dbPath;
        qDebug() << "数据库连接状态: 成功";
    }
    
    TCPserver w;
    w.show();
    
    int result = a.exec();
    
    // 程序结束时释放数据库资源
    DBopr::releaseInstance();
    qDebug() << "数据库资源已释放";
    
    return result;
}
