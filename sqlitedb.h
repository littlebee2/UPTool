#ifndef SQLITEDB_H
#define SQLITEDB_H
#include <QDir>
#include <QDate>
#include <QFileInfo>
#include <QString>
#include <QTime>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlRecord>
#include <QtSql/QSqlQuery>
#include <QVariant>

class sqliteDb
{
public:
    sqliteDb();
    ~sqliteDb();
public:
    bool setDbDir(QString dirPath);//设置数据库存放的路径
    bool creatDbFile(QString dbName);//创建一个db文件
    bool reOpenSql(QString dbName);//打开链接
    bool closeSql();//关闭连接

    bool queryExec(QString dbName,QString sqlStr);//执行sql语句，不获取结果
    bool queryExec(QString dbName,QString sqlStr,QList<QHash<QString,QString>>&data);//执行sql语句，并获取结果
    bool queryExec(QString sqlStr);//执行sql语句，不获取结果
    bool queryExec(QString sqlStr,QList<QHash<QString,QString>>&data);//执行sql语句，并获取结果

    bool addData(QString dbName,QString tableName,QHash<QString,QString>data);
    bool addData(QString tableName,QHash<QString,QString>data);//添加

    bool updateData(QString dbName,QString tableName,QHash<QString,QString>data,QString sqlWhere = "");
    bool updateData(QString tableName,QHash<QString,QString>data,QString sqlWhere = "");

    bool delData(QString dbName,QString tableName,QString sqlWhere);
    bool delData(QString tableName,QString sqlWhere);

    bool getData(QString dbName,QString tableName,QHash<QString,QString> &data,QString sqlwhere="");
    bool getData(QString dbName,QString tableName,QList<QHash<QString,QString>> &data,QString sqlWhere="");//获取数据
    bool getData(QString dbName,QString tableName,QHash<QString,QString> columndata,QList<QHash<QString,QString>> &data,QString sqlWhere="");//获取数据
    bool getData(QString tableName,QHash<QString,QString> &data,QString sqlWhere="");
    bool getData(QString tableName,QList<QHash<QString,QString>> &data,QString sqlWhere="");
    bool getData(QString tableName,QHash<QString,QString> columndata,QList<QHash<QString,QString>> &data,QString sqlWhere = "");

    bool commit();
    bool transaction();//开启事务，从而提高效率

    QString getErrorSql();//获取错误的数据库语句

private:
    QSqlDatabase db;
    QString dbFilePath;//数据库路径
    QString dbDir;//数据库文件夹
    QString databaseName;//数据库名字
    QString errorSqlText;//错误语句
private:
    void errorSql(QString sql);//错误打印
};

#endif // SQLITEDB_H
