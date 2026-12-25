#include "excel.h"
#include "QDebug"
#include <QFile>
#include "./QXlsx/header/xlsxdocument.h"
Excel::Excel()
{

}

void Excel::Creat_Excel(QString filePath)
{
    if(filePath.isEmpty())
    {

    }
    //1.创建excel表格
    QXlsx::Document xlsx;
    // 2. (可选) 设置表头加粗，使其更像表头
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true); // 加粗
    headerFormat.setFontSize(12);   // 字号大一点

    // 重新写入带格式的表头（覆盖刚才的内容）
    xlsx.write(1, 1, "底噪", headerFormat);
    xlsx.write(1, 2, "CH1_增益", headerFormat);
    xlsx.write(1, 3, "CH1_强度", headerFormat);
    xlsx.write(1, 4, "CH2_增益", headerFormat);
    xlsx.write(1, 5, "CH2_强度", headerFormat);
    xlsx.write(1, 6, "CH3_增益", headerFormat);
    xlsx.write(1, 7, "CH3_强度", headerFormat);
    xlsx.write(1, 8, "均值强度", headerFormat);

    //3.保存xcel表格
    if(xlsx.saveAs(filePath))
    {
        qDebug() << "Excel文件已成功保存在桌面:" <<filePath;
    }
    else
    {
        qDebug() << "保存失败!请检查和权限" << filePath;
    }
}

void Excel::Write_Excel(QString filePath)
{
    QXlsx::Document xlsx(filePath);
    if(QFile::exists(filePath))//检查文件是否存在
    {
        if(!xlsx.load())//加载内容
        {
            qDebug() << "加载现有文件失败";
        }
    }

    //2.写入数据
    currentCol++;
    currentRow = 2;
    xlsx.write(currentRow,currentCol,"AA");
    //3.保存文件
    if(xlsx.saveAs(filePath))
    {
        qDebug() << "成功写入数据到" << currentRow << "行" << currentCol << "列";
    }
    else
    {
        qDebug() << "保存文件失败";
    }
}
