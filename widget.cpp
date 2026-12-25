#include "widget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpacerItem>
#include <QPushButton>
#include <QToolButton>
#include <QProcess>
#include <QHBoxLayout>
#include <QFileInfo>
#include <QApplication>
#include <QDebug>
#include <QWindow>
#include <windows.h>
#include <QMouseEvent>
#include "qprocess.h"
Widget::Widget(QWidget *parent)
    : QWidget(parent)

{
    //setWindowIcon(QIcon("://root.ico"));
    setupUI();
    setupSlots();
    setupShortcut();

    coordLabel = new QLabel(this);
    coordLabel->setStyleSheet("font-size: 9px; color:read");
    coordLabel->move(5,5);
    //this->resize(800,600);

    //启动鼠标追踪(否则只有按下时才会触发移动事件）
    this->setMouseTracking(true);
}

Widget::~Widget()
{

}

void Widget::mouseMoveEvent(QMouseEvent *event)
{
    //获取当前鼠标坐标，相对于窗口
    QPoint pos = event->pos();
    coordLabel->setText(QString("X: %1, Y: %2").arg(pos.x()).arg(pos.y()));
}

void Widget::setupUI()
{
    this->setStyleSheet("background-color:rgb(234,247,255)");
    //this->showFullScreen();
    this->setMinimumSize(800,600);
    //窗体整体分为两部分:切换界面和stackwidget
    //窗体整体采用垂直布局
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0,0,0,0);

//1.分区1
    QWidget* partOneWidget = new QWidget(this);
    partOneWidget->setObjectName("partOneWidget");

    QVBoxLayout* partOneLayout = new QVBoxLayout(partOneWidget);
    partOneLayout->setContentsMargins(10, 0, 10, 0);
    partOneLayout->setSpacing(0);

    QSpacerItem* space = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
    partOneLayout->addSpacerItem(space);

    //QStringList names = {"主界面", "库查找", "汇编转换"};
    QStringList names = {"主界面", "库查找", "汇编转换","Riss图显","MRK3Link界面"};
    int corners[][4] = {{0, 20, 0, 20}, {0, 0, 0, 0}, {0, 20, 0, 20},{0, 0, 0, 0}};

    btnPartOneGroup = new QButtonGroup(this);

    for ( int i = 0; i < names.size(); i++ )
    {
        QToolButton* btn = new QToolButton(this);

        // 设置按钮样式
        btn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

        // 设置按钮的文字、图标
        btn->setText(QString("%1").arg(names.at(i)));
        /*btn->setIcon(QIcon(QPixmap(icons[i])));
            btn->setIconSize(QSize(32, 32))*/;

        // 设置按钮的样式表
        QString style = R"(
            QToolButton {
                    border: 1px solid #C0DCF2;
                    font: 14px "Microsoft YaHei";
                    color: #386487;
                    padding:5px;
                    background: #DEF0FE;
            }
            QToolButton:hover {
                    background: #C0DEF5;
            }
            QToolButton:checked {
                    background: #C0DEF5;
            }
         )";

        QString s = R"(
                    QToolButton {
                    border-top-left-radius: %1px;
                    border-top-right-radius: %2px;
                    border-bottom-left-radius: %3px;
                    border-bottom-right-radius: %4px;
                }
            )";
        style += s.arg(corners[i][0]).arg(corners[i][1]).arg(corners[i][2]).arg(corners[i][3]);

        btn->setStyleSheet(style);

        // 设置按钮可选中类似复选框的功能
        btn->setCheckable(true);

        btnPartOneGroup->addButton(btn, i);

        // 关联信号槽
        connect(btn, &QToolButton::clicked, this, &Widget::buttonClicked);

        partOneLayout->addWidget(btn);
    }

    QSpacerItem* space2 = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
    partOneLayout->addSpacerItem(space2);

    mainLayout->addWidget(partOneWidget,1);

    //分区2
    QWidget* RightWidget = new QWidget(this);

    QVBoxLayout* bottomLayout = new QVBoxLayout(RightWidget);
    bottomLayout->setSpacing(0);
    bottomLayout->setContentsMargins(0, 5, 0, 5);

    stackedWidget = new QStackedWidget(this);
    stackedWidget->setObjectName("stackedWidget");
    stackedWidget->setStyleSheet("#stackedWidget{background-color:rgb(220,240,255);}");

    printwidget = new prinwDIGET(this);
    printwidget->setObjectName("RssiPrint");

    masterWidget = new MasterWidget(this);
    stackedWidget->addWidget(masterWidget);
    //stackedWidget->addWidget(new controlWidget(this));
//        stackedWidget->addWidget(new PieWidget());

    searchkuwidget = new searchKuwidget(this);
    stackedWidget->addWidget(searchkuwidget);

    asmWidget = new asmwidget(this);
    stackedWidget->addWidget(asmWidget);


    stackedWidget->addWidget(printwidget);


    mrklinkwidget = new MRK3Link(this);
    stackedWidget->addWidget(mrklinkwidget);

    bottomLayout->addWidget(stackedWidget);

    mainLayout->addWidget(RightWidget,9);

    // 默认选中第1项
    btnPartOneGroup->button(0)->click();
}

void Widget::setupSlots()
{
    connect(masterWidget,&MasterWidget::sendCompare,this,&Widget::RecvCompare);
}

//void Widget::addWindow(QString processName, QString lpClassName,  QString lpWindowName)
void Widget::addWindow(HWND *hwnd ,QString processName, std::wstring lpClassName,  std::wstring lpWindowName)
{
    QProcess *process = new QProcess(this);
    connect(qApp, &QApplication::aboutToQuit, [process]() {
        process->kill();
        process->waitForFinished();
    });
    process->start(processName);
    process->waitForStarted();
    process->waitForFinished(500);

    //*hwnd = FindWindow(L"Chrome_WidgetWin_1",L"Logic 2 [Logic16 - Connected] [Session 0]");
    *hwnd = FindWindow(lpClassName.c_str(),lpWindowName.c_str());
    if(!IsWindow(*hwnd))
    {
        qDebug() << "句柄无效";
        QWidget *emptyPage = new QWidget();
        stackedWidget->addWidget(emptyPage);
        return;
    }
    QWindow *window = QWindow::fromWinId((WId)*hwnd);
    QWidget *widget = QWidget::createWindowContainer(window);

    stackedWidget->addWidget(widget);
}

void Widget::simulateRightClick(int x, int y)
{
    //1.移动鼠标到指定屏幕坐标
    SetCursorPos(x, y);
    //2.模拟鼠标右键按下
    mouse_event(MOUSEEVENTF_RIGHTDOWN,x,y,0,0);

    mouse_event(MOUSEEVENTF_RIGHTUP,x,y,0,0);
}

void Widget::simulateleftClick(int x, int y)
{
    //1.移动鼠标到指定屏幕坐标
    SetCursorPos(x, y);
    //2.模拟鼠标右键按下
    mouse_event(MOUSEEVENTF_LEFTDOWN,x,y,0,0);

    mouse_event(MOUSEEVENTF_LEFTUP,x,y,0,0);
}

void Widget::setupShortcut()
{
    QLabel label("press Ctrl+C to trigger shortcut");
    label.resize(300,100);
    label.show();
    //创建快捷键
    QShortcut *shortcut = new QShortcut(QKeySequence(Qt::CTRL, Qt::Key_S),&label);
    connect(shortcut,&QShortcut::activated,[]()
    {
        qDebug() << "press Ctrl+C";
    });
}

void Widget::buttonClicked()
{
    // 识别按下了哪个按钮
    int index = btnPartOneGroup->checkedId();
    stackedWidget->setCurrentIndex(index);
    if(index == 1)
    {
//        if(!IsWindow(externLogic))
//        {
//            std::wstring className = L"Chrome_WidgetWin_1";
//            std::wstring windowTitle = L"Logic 2 [Logic16 - Connected] [Session 0]";
//            addWindow(&externLogic,"E:\\Program Files\\Logic\\Logic.exe",className,windowTitle);
//        }
    }
//    if(index == 2)
//    {
//        if(!IsWindow(externCompare))
//        {
//            std::wstring className = L"TViewForm";
//            std::wstring windowTitle = L"主页 - Beyond Compare";
//            addWindow(&externCompare,"E:\\compare\\Beyond_Compare_4.4.2.26348_64bit_Green\\BCompare\\BCompare.exe",className,windowTitle);

//        }
//    }
//    if(index == 1)
//    {
//        simulateleftClick(989,70);
//        QThread::msleep(2);
//        simulateRightClick(1679,139);
//        QThread::msleep(3000);
//        simulateleftClick(1744,527);
    //    }
}
#include "externtool.h"
void Widget::RecvCompare(const QString &filePath1, const QString &filePath2)
{
    ExternTool externtool;
    externtool.compareFileWithExternalTool(filePath1,filePath2);
//    if(!IsWindow(externCompare))
//    {
//        ExternTool externtool;
//        externtool.compareFileWithExternalTool(filePath1,filePath2);
//    }
//    else
//    {
//        COPYDATASTRUCT cds;
//        cds.dwData = 1;
//        SendMessage(externCompare)
//    }
}

