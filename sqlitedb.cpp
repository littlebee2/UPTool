#include "sqlitedb.h"
#include <QDebug>
sqliteDb::sqliteDb()
{
    dbDir = QDir::currentPath();
}

sqliteDb::~sqliteDb()
{

}

//设置数据库存放的路径
bool sqliteDb::setDbDir(QString dirPath)
{
    QDir dir(dirPath);
    if(dir.exists())
    {
        dbDir = dirPath;
        return true;
    }
    else
    {
        return false;
    }
}

//创建一个db文件
bool sqliteDb::creatDbFile(QString dbName)
{
    QString fileName = (dbDir + "/" + dbName + ".db");
    QFile file(fileName);
    if(file.open(QIODevice::WriteOnly))
    {
        file.close();
    }
    else
    {
        return  false;
    }
    return true;
}

//打开链接
bool sqliteDb::reOpenSql(QString dbName)
{
    QString fileName = (dbDir + "/" + dbName + ".db");
    if(!QFile::exists(fileName))
    {
        qDebug() << fileName << " 不存在";
        return false; //数据库不存在
    }
    QFileInfo file(fileName);//查看文件属性
    if(file.suffix() != "db")//查看文件类型是否符合
    {
        qDebug() << fileName << "文件类型不符合";
        return false;
    }
    db = QSqlDatabase::database(dbName);
    if(!db.isValid())
    {
        db = QSqlDatabase::addDatabase("QSQLITE",dbName);
        db.setDatabaseName(fileName);
        if(!db.open())
        {
            qDebug() << fileName << "打开失败";
            return false;
        }
    }
    dbFilePath = fileName;
    databaseName = dbName;//数据库名称
    return true;
}

//关闭连接
bool sqliteDb::closeSql()
{
    if(databaseName.isEmpty())
        return true;
    if(!QFile::exists(dbFilePath))
    {
        return false;//数据库不存在
    }
    db = QSqlDatabase::database(databaseName);
    if(!db.isValid())
    {
        return true;
    }
    db.close();
    db = QSqlDatabase::database();
    QSqlDatabase::removeDatabase(databaseName);
    databaseName = "";
    dbFilePath = "";
    return true;
}

//执行sql语句，不获取结果
bool sqliteDb::queryExec(QString dbName, QString sqlStr)
{
    if(databaseName.isEmpty())
    {
        if(!reOpenSql(dbName))
        {
            return false;
        }
    }
    QSqlQuery query(QSqlDatabase::database(dbName,true));
    if(!query.exec(sqlStr))
    {
        errorSql(sqlStr);
        return false;
    }
    return true;
}

//执行sql语句，并获取结果
bool sqliteDb::queryExec(QString dbName, QString sqlStr, QList<QHash<QString, QString> > &data)
{
    data.clear();
    if(databaseName.isEmpty())
    {
        if(!reOpenSql(dbName))
        {
            return false;
        }
    }
    QSqlQuery query(QSqlDatabase::database(dbName,true));
    if(!query.exec(sqlStr))
    {
        errorSql(sqlStr);
        return false;
    }
    QSqlRecord rec = query.record();
    while(query.next())
    {
        QHash<QString,QString>rowData;
        for(int i = 0; i < rec.count(); i++)
        {
            QVariant::Type ty = query.value(i).type();
            if(QVariant::Type::Date == ty)
            {
                QDate temp = query.value(i).toDate();
                rowData[rec.fieldName(i)] = temp.toString("yyyy-MM-dd");
            }
            else if(QVariant::Type::Time == ty)
            {
                QTime temp = query.value(i).toTime();
                rowData[rec.fieldName(i)] = temp.toString("hh:mm:ss");
            }
            else if(QVariant::Type::DateTime == ty)
            {
                QDateTime temp = query.value(i).toDateTime();
                rowData[rec.fieldName(i)] = temp.toString("yyyy-MM-dd hh:mm:ss");
            }
            else
                rowData[rec.fieldName(i)] = query.value(i).toString();
        }
        data.append(rowData);
    }
    return true;
}

bool sqliteDb::queryExec(QString sqlStr)
{
    if(databaseName.isEmpty())
        return false;
    return queryExec(databaseName,sqlStr);
}

bool sqliteDb::queryExec(QString sqlStr, QList<QHash<QString, QString> > &data)
{
    if(databaseName.isEmpty())
        return false;
    return queryExec(databaseName,sqlStr,data);
}

//添加
bool sqliteDb::addData(QString dbName, QString tableName, QHash<QString, QString> data)
{
    if(data.isEmpty())
        return false;
    QString queryStr = "insert into " + tableName + " ";
    QString fieldStr = "(",valuesStr = "values(";
    QHash<QString,QString>::iterator it;
    for(it = data.begin(); it != data.end(); ++it)
    {
        fieldStr += it.key() + ",";
        valuesStr += "'" + it.value() + "',";
    }
    fieldStr = fieldStr.left(fieldStr.length()-1);
    valuesStr = valuesStr.left(valuesStr.length()-1);
    fieldStr += ")";
    valuesStr +=")";
    queryStr += fieldStr + " " + valuesStr;
    //qDebug() << queryStr;
    if(!queryExec(dbName,queryStr))
    {
        return false;
    }
    return true;

}

bool sqliteDb::addData(QString tableName, QHash<QString, QString> data)
{
    if(databaseName.isEmpty())
        return false;
    return addData(databaseName,tableName,data);
}

//修改
bool sqliteDb::updateData(QString dbName, QString tableName, QHash<QString, QString> data, QString sqlWhere)
{
    QString queryStr = "update " + tableName + " ";
    QHash<QString,QString>::iterator it;
    QString setStr = "set ";
    for(it = data.begin(); it != data.end(); ++it)
    {
        setStr += it.key() + "='" + it.value() + "'";
        setStr += ",";
    }
    setStr = setStr.left(setStr.length()-1);
    queryStr += setStr;
    if(!sqlWhere.isEmpty())
        queryStr += " " + sqlWhere;
    if(!queryExec(dbName,queryStr))
    {
        return false;
    }
    return true;
}

bool sqliteDb::updateData(QString tableName, QHash<QString, QString> data, QString sqlWhere)
{
    if(databaseName.isEmpty())
        return false;
    return updateData(databaseName,tableName,data,sqlWhere);
}

//删除
bool sqliteDb::delData(QString dbName, QString tableName, QString sqlWhere)
{
    QString queryStr = "delete from " + tableName;
    if(!sqlWhere.isEmpty())
        queryStr += " " + sqlWhere;
    if(!queryExec(dbName,queryStr))
    {
        return false;
    }
    return true;
}

bool sqliteDb::delData(QString tableName, QString sqlWhere)
{
    if(databaseName.isEmpty())
        return false;
    return delData(databaseName,tableName,sqlWhere);
}

//获取数据
bool sqliteDb::getData(QString dbName, QString tableName, QHash<QString, QString> &data, QString sqlwhere)
{
    data.clear();
    QList<QHash<QString,QString>> dataList;
    if(!getData(dbName,tableName,dataList,sqlwhere))
    {
        return false;
    }
    return true;
}

//获取数据
bool sqliteDb::getData(QString dbName, QString tableName, QList<QHash<QString, QString> > &data, QString sqlWhere)
{
    QString queryStr = "select * from " + tableName;
    if(!sqlWhere.isEmpty())
        queryStr += " " + sqlWhere;
    if(!queryExec(dbName,queryStr,data))
    {
        return false;
    }
    return true;
}

bool sqliteDb::getData(QString dbName, QString tableName, QHash<QString, QString> columndata, QList<QHash<QString, QString> > &data, QString sqlWhere)
{
    QString colunmStr;
    if(columndata.count() == 0)
        colunmStr ="*";
    else
    {
        QStringList keys = columndata.keys();
        for(auto key : keys)
        {
            QString column = QString("%1 AS `%2`").arg(key).arg(columndata[key]);
            if(!colunmStr.isEmpty())
                colunmStr += ",";
            colunmStr += column;
        }
    }
    QString queryStr = QString("SELECT %1 FROM %2 %3").arg(colunmStr).arg(tableName).arg(sqlWhere);
    if(!queryExec(dbName,queryStr,data))
    {
        return false;
    }
    return true;
}

bool sqliteDb::getData(QString tableName, QHash<QString, QString> &data, QString sqlWhere)
{
    if(databaseName.isEmpty())
        return false;
    return getData(databaseName,tableName,data,sqlWhere);
}

bool sqliteDb::getData(QString tableName, QList<QHash<QString, QString> > &data, QString sqlWhere)
{
    if(databaseName.isEmpty())
        return false;
    return getData(databaseName,tableName,data,sqlWhere);
}

bool sqliteDb::getData(QString tableName, QHash<QString, QString> columndata, QList<QHash<QString, QString> > &data, QString sqlWhere)
{
    if(databaseName.isEmpty())
        return false;
    return getData(databaseName,tableName,columndata,data,sqlWhere);
}

bool sqliteDb::commit()
{
    if(databaseName.isEmpty())
        return false;
    return db.commit();
}

bool sqliteDb::transaction()
{
    if(databaseName.isEmpty())
        return false;
    return db.transaction();
}

QString sqliteDb::getErrorSql()
{
    if(databaseName.isEmpty())
    {
        return "db not setting";//数据库未设置
    }
    return errorSqlText;
}


void sqliteDb::errorSql(QString sql)
{
    errorSqlText = sql;
    //qDebug()<<QString("数据库执行错误:%1 ").arg(sql.toUtf8().constData());
}
