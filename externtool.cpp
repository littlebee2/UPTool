#include "externtool.h"
#include <QDebug>
#include <QWindow>
#include <QWidget>
#include <QtWidgets/QWidget>
#include <windows.h>
#include <QThread>
ExternTool::ExternTool()
{

}

void ExternTool::compareFileWithExternalTool(const QString &filePath1, const QString &filePath2)
{
    QProcess *process = new QProcess();
    //1.设置compare.exe的完整路径
    QString program = "E:\\compare\\Beyond_Compare_4.4.2.26348_64bit_Green\\BCompare\\BCompare.exe";
    QStringList arguments;
    arguments << filePath1 <<filePath2;
//采用分离式:外部程序启动后不会随着
    bool started = process->startDetached(program, arguments);

    if(
            
            started)
    {
        qDebug() << "启动启动 compare.exe";
        return;
    }
    else
    {
        qDebug() << "无法启动 Beyond Compare,请检查路径是否正确";
    }
}

void ExternTool::mrk3LinkExternalTool()
{
    QProcess *process = new QProcess();
    //1.设置compare.exe的完整路径
    QString program = "E:\\Synopsys\\ipp-mrk3-e\\M-2017.03\\win64\bin\\WINbin\\MRK3Link.exe";
//采用分离式:外部程序启动后不会随着
    bool started = process->startDetached("h");
    if(started)
    {
        qDebug() << "启动启动 compare.exe";
        return;
    }
    else
    {
        qDebug() << "无法启动 Beyond Compare,请检查路径是否正确";
    }
}

