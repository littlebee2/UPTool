#include "fileoperation.h"
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QDebug>
#include <QMessageBox>
#include <QVector>
fileOperation::fileOperation()
{

}

fileOperation::~fileOperation()
{

}

void fileOperation::processFile(const QString &filePath, QList<QByteArray> &dataBlocks)
{
    // 读取文件内容
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Failed to open file";
            return;
        }
        QTextStream in(&file);
        // 设置合适的编码格式
        in.setCodec("UTF-8");
        QString content = in.readAll();
        if (content.isEmpty())
        {
            qDebug() << "Content is empty after reading.";
        }
        else
        {
//            qDebug() << "File content:" << content;
        }
        file.close();

        // 提取所有 { ... } 块
        QRegularExpression re(R"(\{([^\}]+)\})");
        QRegularExpressionMatchIterator i = re.globalMatch(content);

        while (i.hasNext())
        {
            QRegularExpressionMatch match = i.next();
            QString dataStr = match.captured(1).trimmed();

            // 分割字节值并构建 QByteArray
            QStringList bytesList = dataStr.split(',');
            QByteArray byteArray;
//            for (const QString &byteStr : bytesList)
            for(uint8_t i=0; i < bytesList.size()-1; ++i)
            {
                int value = bytesList[i].trimmed().toInt(nullptr, 0); // 自动检测进制（0x前缀表示十六进制）
                byteArray.append(static_cast<uint8_t>(value));
            }

            dataBlocks.append(byteArray);
        }
}

int fileOperation::splitFile_SaveRight(const QString &inputFilePath,
                                       const QString &outputFilePath,
                                       const QString & delimiter)
{
    //打开输入文件
    QFile inputFile(inputFilePath);
    if(!inputFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "无法打开输入文件";
        return -1;
    }

    QVector<DataEntry> dataList;
    QTextStream in(&inputFile);

    while(!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if(line.isEmpty())
            continue;

        QStringList parts = line.split(delimiter);
        if(parts.size() != 2)
            continue;

        bool ok;
        double time = parts[0].toDouble(&ok);
        if(!ok)
            continue;

        dataList.append({time,parts[1]});
    }
    inputFile.close();

    //打开输出文件并清空内容
    QFile outputFile(outputFilePath);
    if(!outputFile.open(QIODevice::WriteOnly |
                        QIODevice::Truncate |
                        QIODevice::Text))
    {
        qDebug() << "无法打开输出文件";
        return -2;
    }


    QTextStream out(&outputFile);

    if(dataList.isEmpty())
    {
        outputFile.close();
        return -3;
    }

    QString currentLine = dataList[0].value;
    double preTime = dataList[0].time;

    for(int i = 1; i < dataList.size(); ++i)
    {
        double diff = dataList[i].time - preTime;
        if(diff < 0.005)
        {
            currentLine += " " + dataList[i].value;
        }
        else
        {
            out <<currentLine << "\n";
            currentLine = dataList[i].value;
        }
        preTime = dataList[i].time;
    }
    //写入最后一行
    out << currentLine << "\n";

    outputFile.close();

    qDebug() << "处理完成,结果已写入" << outputFilePath;
    return 0;
}
