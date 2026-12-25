#include "widget.h"
#include <QApplication>
#include <QDebug>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QString styleSheet = R"(
            QPlainTextEdit {
                font-family: Consolas;
                font-size: 14px;
                line-height: 20px; /* 行间距 */
                padding: 5px;
                background-color: #f8f8f8;
                color: #333;
            }
        )";
    a.setStyleSheet(styleSheet);
    Widget w;
    QIcon icon(":/Other files/ico/root.ico");
    if(icon.isNull())
    {
        qDebug() << "图标加载失败";
    }
    else
    {
        w.setWindowIcon(icon);
    }

    w.show();
    return a.exec();
}
