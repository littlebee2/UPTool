#include "masterwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpacerItem>
#include <QPushButton>
#include <QTextEdit>
#include <QToolButton>
#include "comwidget.h"
#include "controlwidget.h"
#include <QDebug>
#include <QMessageBox>
#include <QFutureWatcher>
#include <QtConcurrent/QtConcurrentRun>
#include "fileoperation.h"
#include <QToolTip>
#include "si3933widget.h"
#include <QCoreApplication>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include "testfilewidget.h"
#include <QDesktopServices>
#include <QUrl>
#include "externtool.h"
#include "prinwdiget.h"
MasterWidget::MasterWidget(QWidget *parent) : QWidget(parent)
  , m_serialWorker(new SerialWorker)
  , workerThread(new QThread(this))
{
    setupUI();
    setupSQL();
    setupSlots();

    // 2. 右键菜单：退出程序
    mExitMenu = new QMenu(partOneStackWidget);
    mExitAct = new QAction();
    mExitAct->setText(tr("切换db"));
//    mExitAct->setIcon(QIcon(":/res/close.png"));
    mExitMenu->addAction(mExitAct);
    dbFlag = false;
    connect(mExitAct, &QAction::triggered, this, [=]()
    {
        if(dbFlag == false)
        {
            partOneStackWidget->setCurrentIndex(1);
        }
        else
        {
            partOneStackWidget->setCurrentIndex(0);
        }
        dbFlag = dbFlag == false ? true : false;
    });


    m_serialWorker->moveToThread(workerThread);

    //启动工作线程
    workerThread->start();

    connect(m_serialWorker,&SerialWorker::debugPrintf,this,&MasterWidget::handlerDebugRecived);
    if(!ProjectVal.isEmpty())
    {
        QMetaObject::invokeMethod(m_serialWorker,"InitProjectMsg",Qt::QueuedConnection,Q_ARG(QStringList,ProjectVal));
    }
    mockdatabaseData();
}

MasterWidget::~MasterWidget()
{
    workerThread->quit();
    workerThread->wait();

    delete m_serialWorker;
    delete comwidget;
    db->closeSql();
    delete db;
}

void MasterWidget::contextMenuEvent(QContextMenuEvent *event)
{
    mExitMenu->exec(QCursor::pos());
    event->accept();
}

void MasterWidget::setupUI()
{
    this->setStyleSheet("background-color:rgb(234,247,255)");
    //this->setMinimumSize(1920,1080);
    //窗体整体分为四部分:标题栏; 分区1(debug输出栏+数据库操作栏+数据库显示栏); 分区2(用于切换stackwidget); 分区3(stackwidget);
    //窗体整体采用垂直布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0,0,0,0);

//1.分区1(debug输出栏+数据库操作栏+数据库显示栏)
    QWidget *partOneWidget = new QWidget(this);
    partOneWidget->setObjectName("partOneWidget");

    //采用水平布局
    QHBoxLayout *partOneLayout = new QHBoxLayout(partOneWidget);
    partOneLayout->setSpacing(0);
    partOneLayout->setContentsMargins(10,10,10,10);
    //①debug输出栏
    textEditPartOne = new QTextEdit(this);
    textEditPartOne->setObjectName("textEditPartOne");
    textEditPartOne->setStyleSheet("#textEditPartOne{background-color:rgb(220,240,255);}");
    //textEditPartOne->setTextColor(QColor(0x2B,0x6b,0x2b));
//    textEditPartOne->setReadOnly(true);
    partOneLayout->addWidget(textEditPartOne,10);

//2. stack 区
    partOneStackWidget = new QStackedWidget();
    partOneLayout->addWidget(partOneStackWidget,13);

    QWidget *dbWidget = new QWidget();
    QHBoxLayout *dbLayout = new QHBoxLayout(dbWidget);
    dbLayout->setSpacing(0);
    dbLayout->setContentsMargins(0, 0, 0, 0);

    //②数据库操作栏
    QVBoxLayout *btnPartOneLayout = new QVBoxLayout();
    btnPartOneGroup = new QButtonGroup();
    QStringList btnnames = {"查询数据库", "修改数据库", "删除数据库", "添加数据库", "添加一行", "查询钥匙", "切换钥匙", "同步代码","打开目录","导出ULP","测试Rssi","清空"};
    for ( int i = 0; i < btnnames.size(); i++ )
    {
        QPushButton* btn = new QPushButton(this);

        // 设置按钮的文字、图标
        btn->setText(QString("%1").arg(btnnames.at(i)));

        // 设置按钮的样式表
        QString style = R"(
            QPushButton {
                border: 1px solid #C0DCF2;
                font: 14px "Microsoft YaHei";
                color: #000000;
                padding:5px;
                background: #E0E0E0;
            }
            QPushButton:hover {
                background: #C0DEF5;
            }
            QPushButton:checked {
                background: #C0DEF5;
            }
        )";
        btn->setStyleSheet(style);

        btnPartOneGroup->addButton(btn, i);

        btnPartOneLayout->addWidget(btn);
    }
    dbLayout->addLayout(btnPartOneLayout);

    //③tablewidget
    tableWidgetPartOne = new QTableWidget(this);
    tableWidgetPartOne->setFont(QFont("Microsoft YaHei",9));
    tableWidgetPartOne->setSelectionMode(QAbstractItemView::SingleSelection);
    tableWidgetPartOne->setSelectionBehavior(QAbstractItemView::SelectRows);
    //设置间隔变色
    tableWidgetPartOne->setAlternatingRowColors(true);//隔行变色
    //ui->tableWidget->setPalette(QPalette(QColor()))
    tableWidgetPartOne->setPalette(QPalette(Qt::gray));

    tableWidgetPartOne->setStyleSheet("QTableView::item:selected { background-color:#0078D7; color:white;}");
    //鼠标悬停在单元格显示提示内容
    //启用鼠标跟踪功能
    tableWidgetPartOne->setMouseTracking(true);

    QStringList headerList;
    headerList << "工程名" << "调制方式" << "编码方式" << "波特率" << "头文件路径" << "PKE参数";

    tableWidgetPartOne->setColumnCount(headerList.size());
    tableWidgetPartOne->setHorizontalHeaderLabels(headerList);

    dbLayout->addWidget(tableWidgetPartOne);

    partOneStackWidget->addWidget(dbWidget);


    QWidget *dbWidget1 = new QWidget();
    QHBoxLayout *dbLayout1 = new QHBoxLayout(dbWidget1);
    dbLayout1->setSpacing(0);
    dbLayout1->setContentsMargins(0, 0, 0, 0);

    //②数据库操作栏
    QVBoxLayout *btnPartOneLayout1 = new QVBoxLayout();
    btnPartOneGroup1 = new QButtonGroup();
    QStringList btnnames1 = {"查询全部", "查看详情","清空"};
    for ( int i = 0; i < btnnames1.size(); i++ )
    {
        QPushButton* btn = new QPushButton(this);

        // 设置按钮的文字、图标
        btn->setText(QString("%1").arg(btnnames.at(i)));

        // 设置按钮的样式表
        QString style = R"(
            QPushButton {
                border: 1px solid #C0DCF2;
                font: 14px "Microsoft YaHei";
                color: #000000;
                padding:5px;
                background: #E0E0E0;
            }
            QPushButton:hover {
                background: #C0DEF5;
            }
            QPushButton:checked {
                background: #C0DEF5;
            }
        )";
        btn->setStyleSheet(style);

        btnPartOneGroup1->addButton(btn, i);

        btnPartOneLayout1->addWidget(btn);
    }
    dbLayout1->addLayout(btnPartOneLayout1,2);

    m_listWidget = new ProjectListWidget();
    m_listWidget  ->setStyleSheet("background-color:rgb(234,247,255)");
    dbLayout1->addWidget(m_listWidget, 8);

    partOneStackWidget->addWidget(dbWidget1);

    mainLayout->addWidget(partOneWidget);

//2.分区2
    QWidget* partTwoWidget = new QWidget(this);
    partTwoWidget->setObjectName("partTwoWidget");

    QHBoxLayout* partTwoLayout = new QHBoxLayout(partTwoWidget);
    partTwoLayout->setContentsMargins(0, 10, 0, 10);
    partTwoLayout->setSpacing(0);

    QSpacerItem* space = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
    partTwoLayout->addSpacerItem(space);

    QStringList names = {"通讯界面", "操作界面","Si3933界面","配置钥匙界面","测试文件生成","升级界面","CN200数据库","Float24计算"};
    int corners[9][4] = {{20, 0, 20, 0}, {0, 0, 0, 0}, {0, 20, 0, 20},{0, 0, 0, 0},
                         {0, 20, 0, 20},{0, 20, 0, 20},{0, 20, 0, 20},{0, 20, 0, 20},
                         {0, 20, 0, 20}};

    btnPartTowGroup = new QButtonGroup(this);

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

        btnPartTowGroup->addButton(btn, i);

        // 关联信号槽
        connect(btn, &QToolButton::clicked, this, &MasterWidget::buttonClicked);

        partTwoLayout->addWidget(btn);
        }

        QSpacerItem* space2 = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
        partTwoLayout->addSpacerItem(space2);

        mainLayout->addWidget(partTwoWidget);

//分区3


        QWidget* bottomWidget = new QWidget(this);

        QVBoxLayout* bottomLayout = new QVBoxLayout(bottomWidget);
        bottomLayout->setSpacing(0);
        bottomLayout->setContentsMargins(5, 0, 5, 0);

        stackedWidget = new QStackedWidget(this);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setStyleSheet("#stackedWidget{background-color:rgb(220,240,255);}");

        comwidget = new comWidget(m_serialWorker,this);
        stackedWidget->addWidget(comwidget);

        controlwidget = new controlWidget(this);
        stackedWidget->addWidget(controlwidget);

        si3933Widget = new Si3933widget(this);
        stackedWidget->addWidget(si3933Widget);

        otherWidget = new otherwidget(m_serialWorker,this);
        stackedWidget->addWidget(otherWidget);

        testFilewidget = new TestFileWidget(this);
        stackedWidget->addWidget(testFilewidget);

        upDatewidget = new updatawidget(this);
        stackedWidget->addWidget(upDatewidget);

        cn200widget = new CN200Widget(this);
        stackedWidget->addWidget(cn200widget);

        calwidget = new CalWidget(this);
        stackedWidget->addWidget(calwidget);

        bottomLayout->addWidget(stackedWidget);

        mainLayout->addWidget(bottomWidget);

        // 默认选中第1项
        btnPartTowGroup->button(0)->click();
}

void MasterWidget::setupSQL()
{
    db = new sqliteDb();
//    QString dbPath = "D:\\chenrufu_manger\\SVN_K2\\crf\\TestTool\\CG-TestTool\\db";
    QString dbPath = "D:\\chenrufu_manger\\SVN_K2\\crk_2\\TestTool\\CG-TestTool\\db";
    db->setDbDir(dbPath);
    //qDebug() << dbPath;
    //db->setDbDir(QDir::currentPath());
    if(!db->reOpenSql("CGTestTool"))//返回false则创建sql
    {
        db->creatDbFile("CGTestTool");
        if(!db->reOpenSql("CGTestTool"))
        {
            qDebug() << "打开数据库失败";
            return;
        }
        //新建表
        if(!db->queryExec("CGTestTool","CREATE TABLE keyMsg("
                         " ProjectName    INT PRIMARY KEY       NOT NULL,"
                         " MODULATION     VARCHAR(20) NOT NULL,"
                         " ENCODING       VARCHAR(20) NOT NULL,"
                         " BAUDRATE       INT NOT NULL,"
                         " HEADFILEPATH   VARCHAR(1024) NOT NULL,"
                         " DESCRIPTION    VARCHAR(1024) NOT NULL"
                         ");"))
        {
            qDebug() << db->getErrorSql();
            return;
        }
        //qDebug() << "创建COMPANY表成功";
    }
//    db->transaction();//开启事务
//    //增加记录
//    QHash<QString,QString> addHash;
//    addHash["ProjectName"] = QString::number(7291);
//    addHash["MODULATION"] = "FSK";
//    addHash["ENCODING"] = "Manchester";
//    addHash["BAUDRATE"] = QString::number(9697);
//    addHash["HEADFILEPATH"] = "D:/chenrufu_manger/private_code/CG_TestTool/cmt2300/cmt2300a_params.h";
//    addHash["DESCRIPTION"] = "适用于雷诺风朗ID46,科雷嘉ID46,ScenicIII,MeganeIII,LagunaIII,GrandScrenicIII,Flunce,风景";

//    if(!db->addData("keyMsg",addHash))
//    {
//        qDebug() << db->getErrorSql();
//        return;
//    }
    //查询
    QList<QHash<QString,QString>> data;
    QHash<QString,QString> getHash;
    if(!db->getData("keyMsg",data))
    {
        qDebug() << db->getErrorSql();
        return;
    }

    db->commit();//结束事务
    for(auto it:data)
    {
        tableAppendOneRow(it["ProjectName"],it["MODULATION"],it["ENCODING"],it["BAUDRATE"],it["HEADFILEPATH"],it["DESCRIPTION"]);
        ProjectVal.append(it["ProjectName"]);
    }
}

void MasterWidget::setupSlots()
{
    connect(btnPartOneGroup->button(checkSQL),&QPushButton::clicked,this,&MasterWidget::bnt_sqlcheck_clicked);
    connect(btnPartOneGroup->button(updateSQL),&QPushButton::clicked,this,&MasterWidget::bnt_sqlupdate_clicked);
    connect(btnPartOneGroup->button(delSQL),&QPushButton::clicked,this,&MasterWidget::bnt_sqldel_clicked);
    connect(btnPartOneGroup->button(addSQL),&QPushButton::clicked,this,&MasterWidget::bnt_sqladd_clicked);
    connect(btnPartOneGroup->button(addOneRow),&QPushButton::clicked,this,&MasterWidget::bnt_addtableRow_clicked);
    connect(btnPartOneGroup->button(checkKey),&QPushButton::clicked,this,&MasterWidget::bnt_checkKey_clicked);
    connect(btnPartOneGroup->button(changeKey),&QPushButton::clicked,this,&MasterWidget::bnt_changekey_clicked);
    connect(btnPartOneGroup->button(SyncCode),&QPushButton::clicked,this,&MasterWidget::bnt_SyncCode_clicked);
    connect(btnPartOneGroup->button(OpenFilePath),&QPushButton::clicked,this,&MasterWidget::bnt_OpenFilePath_clicked);
    connect(btnPartOneGroup->button(ExportUlp),&QPushButton::clicked,this,&MasterWidget::bnt_ExportUlp_clicked);
    connect(btnPartOneGroup->button(TestRssi),&QPushButton::clicked,this,&MasterWidget::bnt_TestRssi_clicked);
    connect(btnPartOneGroup->button(clearDebugText),&QPushButton::clicked,this,&MasterWidget::bnt_textEditPartOne_clicked);
    connect(btnPartOneGroup->button(downloadtest),&QPushButton::clicked,this,&MasterWidget::bnt_downloadEROM_clicked);
    //启用鼠标跟踪功能
    connect(tableWidgetPartOne,&QTableWidget::entered,this,&MasterWidget::showToolTip);

    connect(si3933Widget,&Si3933widget::sendSi3933Msg,this,&MasterWidget::recvSi3933Msg);
    connect(si3933Widget,&Si3933widget::sendSi3933Command,this,&MasterWidget::recvSi3933Command);
    connect(si3933Widget,&Si3933widget::sendSi3933ReadRegister,this,&MasterWidget::recvSi3933ReadRegister);

    connect(controlwidget,&controlWidget::SendsaveTxt,this,&MasterWidget::RecvSaveTxt);
    connect(controlwidget,&controlWidget::sendCompare,this,&MasterWidget::RecvTxtCompare);
    connect(controlwidget,&controlWidget::sendSaveOpareUlp,this,&MasterWidget::recvSaveOpareUlp);

    connect(upDatewidget,&updatawidget::Debug_Printf,this,&MasterWidget::handlerDebugRecived);
    connect(upDatewidget,&updatawidget::AutoUpateSig,m_serialWorker,&SerialWorker::updateslot);

    connect(m_serialWorker,&SerialWorker::ProgressBar_Range,upDatewidget,&updatawidget::ProgressBar_setRange);
    connect(m_serialWorker,&SerialWorker::ProgressBar_value,upDatewidget,&updatawidget::ProgressBar_Update);

    connect(testFilewidget,&TestFileWidget::DebugPrintf,this,&MasterWidget::handlerDebugRecived);

}

void MasterWidget::showNotification(QWidget *parent, const QString &message, int duration)
{
    QWidget *notif = new QWidget(parent);
    notif->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    notif->setAttribute(Qt::WA_DeleteOnClose);
    notif->resize(250,80);

    //设置背景位半透明
    notif->setStyleSheet("background-color:rgb(0,0,0,160);border-radius:10px;");

    QLabel *label = new QLabel(message,notif);
    label->setWordWrap(true);
    label->setAlignment(Qt::AlignCenter);

    //设置字体
    QFont font = label->font();
    font.setBold(true);
    font.setPointSize(12);
    label->setFont(font);
    //设置字体颜色为红色，对比度高
    label->setStyleSheet("color:red;");

    QVBoxLayout *layout = new QVBoxLayout(notif);
    layout->addWidget(label);
    layout->setContentsMargins(10,10,10,10);
    notif->setLayout(layout);

    //居中显示在父窗口中央
    QPoint center = parent->mapToGlobal(QPoint(parent->width() / 2, parent->height() / 2));
    notif->move(center.x() - notif->width() / 2, center.y() - notif->height() / 2);

    //显示并设置定时器自动关闭
    notif->show();
    QTimer::singleShot(duration,notif,&QWidget::close);
}

void MasterWidget::buttonClicked()
{
    // 识别按下了哪个按钮
    int index = btnPartTowGroup->checkedId();
    stackedWidget->setCurrentIndex(index);
}

void MasterWidget::bnt_sqlcheck_clicked()
{
    clearTableWidget();
    db->transaction();//开启事务
    //查询
    QList<QHash<QString,QString>> data;
    QHash<QString,QString> getHash;
    if(!db->getData("keyMsg",data))
    {
        qDebug() << db->getErrorSql();
        return;
    }

    db->commit();//结束事务

    ProjectVal.clear();
    for(auto it:data)
    {
        tableAppendOneRow(it["ProjectName"],it["MODULATION"],it["ENCODING"],it["BAUDRATE"],it["HEADFILEPATH"],it["DESCRIPTION"]);
        ProjectVal.append(it["ProjectName"]);
    }
    if(!ProjectVal.isEmpty())
    {
        QMetaObject::invokeMethod(m_serialWorker,"InitProjectMsg",Qt::QueuedConnection,Q_ARG(QStringList,ProjectVal));
//        qDebug() << ProjectVal;
    }
    textEditPartOne->append("查询数据库完成");
}

void MasterWidget::bnt_sqlupdate_clicked()
{
    int currentRow = tableWidgetPartOne->currentRow();
    if (currentRow != -1)
    {
        // 初始化存储数据的列表
        QStringList rowData;
        // 遍历该行的所有列
        for (int col = 0; col < tableWidgetPartOne->columnCount(); ++col)
        {
            QTableWidgetItem* item = tableWidgetPartOne->item(currentRow, col);
            if (item != nullptr)
            {
                rowData << item->text();
            }
            else
            {
                // 处理空单元格的情况，比如插入空白字符串
                rowData << "";
            }
        }
        db->transaction();//开启事务
        QHash<QString,QString>updateHash;
        updateHash["MODULATION"] = rowData[1];
        updateHash["ENCODING"] = rowData[2];
        updateHash["BAUDRATE"] = rowData[3];
        updateHash["HEADFILEPATH"] = rowData[4];
        updateHash["DESCRIPTION"] = rowData[5];
        QString sqlWhere = " where ProjectName = " + rowData[0];
        if(!db->updateData("keyMsg", updateHash ,sqlWhere))
        {
            qDebug() << db->getErrorSql();
            textEditPartOne->append("修改数据库失败");
        }
        else
            textEditPartOne->append("修改数据库成功");
         db->commit();//结束事务
    }
    else
    {
        QMessageBox::warning(this,"警告","请选择某一行");
    }
}

void MasterWidget::bnt_sqldel_clicked()
{
    int currentRow = tableWidgetPartOne->currentRow();
    if (currentRow != -1)
    {
        // 初始化存储数据的列表
        QStringList rowData;
        // 遍历该行的所有列
        for (int col = 0; col < tableWidgetPartOne->columnCount(); ++col)
        {
            QTableWidgetItem* item = tableWidgetPartOne->item(currentRow, col);
            if (item != nullptr)
            {
                rowData << item->text();
            }
            else
            {
                // 处理空单元格的情况，比如插入空白字符串
                rowData << "";
            }
        }
        db->transaction();//开启事务
        QString sqlWhere = " where ProjectName = " + rowData[0];
        if(!db->delData("keyMsg",sqlWhere))
        {
            qDebug() << db->getErrorSql();
            textEditPartOne->append("删除数据库失败");
        }
        else
            textEditPartOne->append("删除数据库成功");
         db->commit();//结束事务
    }
    else
    {
        QMessageBox::warning(this,"警告","请选择某一行");
    }
}

void MasterWidget::bnt_sqladd_clicked()
{
    int currentRow = tableWidgetPartOne->currentRow();
    if (currentRow != -1)
    {
        // 初始化存储数据的列表
        QStringList rowData;
        // 遍历该行的所有列
        for (int col = 0; col < tableWidgetPartOne->columnCount(); ++col)
        {
            QTableWidgetItem* item = tableWidgetPartOne->item(currentRow, col);
            if (item != nullptr)
            {
                rowData << item->text();
            }
            else
            {
                // 处理空单元格的情况，比如插入空白字符串
                rowData << "";
            }
        }
        db->transaction();//开启事务
        QHash<QString,QString>addHash;
        addHash["ProjectName"] = rowData[0];
        addHash["MODULATION"] = rowData[1];
        addHash["ENCODING"] = rowData[2];
        addHash["BAUDRATE"] = rowData[3];
        addHash["HEADFILEPATH"] = rowData[4];
        addHash["DESCRIPTION"] = rowData[5];
        if(!db->addData("keyMsg",addHash))
        {
            qDebug() << db->getErrorSql();
            textEditPartOne->append("添加数据库失败");
        }
        else
            textEditPartOne->append("添加数据库成功");
         db->commit();//结束事务
    }
    else
    {
        QMessageBox::warning(this,"警告","请选择某一行");
    }
}

void MasterWidget::bnt_addtableRow_clicked()
{
    tableAppendOneRow(NULL, NULL, NULL, NULL, NULL, NULL);
}

void MasterWidget::bnt_checkKey_clicked()
{
    QByteArray dat;
    dat.append(static_cast<uint8_t>(EVETN_CODE_KEYCODE));
    dat.append(static_cast<uint8_t>(CMD_KEYCODE_QUERY));
    QMetaObject::invokeMethod(m_serialWorker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
}

void MasterWidget::bnt_changekey_clicked()
{
    int currentRow = tableWidgetPartOne->currentRow();
    if (currentRow != -1)
    {
         QFuture<QByteArray> future;
         //使用QtConcurrent 在后台线程执行取反
         future= QtConcurrent::run(this,&MasterWidget::changeKeyProcess, currentRow);
         //监听任务完成信号
         QFutureWatcher<QByteArray> *watcher = new QFutureWatcher<QByteArray>(this);

         connect(watcher,&QFutureWatcher<QByteArray>::finished,[=]()
         {
             QByteArray dat = future.result();
             QMetaObject::invokeMethod(m_serialWorker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
             watcher->deleteLater();
         });
         watcher->setFuture(future);
    }
    else
    {
       QMessageBox::warning(this,"警告","请选择某一行");
    }
}

void MasterWidget::bnt_SyncCode_clicked()
{
    QString filePeth;
    //最后一列
    int currentRow = tableWidgetPartOne->currentRow();
    int lastCol = tableWidgetPartOne->columnCount() - 1;
    QTableWidgetItem* item = tableWidgetPartOne->item(currentRow, lastCol);
    if (item != nullptr)
    {
        filePeth = item->text();
    }
    else
    {
        showNotification(this,"没录入路径",300);
        return;
    }

    QStringList Paths = filePeth.split(",",Qt::SkipEmptyParts);
    if(Paths.size() == 1)
    {
        showNotification(this,"错误:路径为1,没有对比路径",300);
        return;
    }
    else if(Paths.size() == 2)
    {
        ExternTool externtool;
        externtool.compareFileWithExternalTool(Paths.at(0),Paths.at(1));
    }
    else
    {
        showNotification(this,"录入路径太多",300);
    }
}

void MasterWidget::bnt_OpenFilePath_clicked()
{
    QString filePeth;
    //最后一列
    int currentRow = tableWidgetPartOne->currentRow();
    int lastCol = tableWidgetPartOne->columnCount() - 1;
    QTableWidgetItem* item = tableWidgetPartOne->item(currentRow, lastCol);
    if (item != nullptr)
    {
        filePeth = item->text();
    }
    else
    {
        showNotification(this,"没录入路径",300);
        return;
    }

    QStringList Paths = filePeth.split(",",Qt::SkipEmptyParts);
    if(Paths.size() == 1)
    {
        //直接打开文件夹
        QDesktopServices::openUrl(QUrl::fromLocalFile(Paths.at(0)));
    }
    else if(Paths.size() == 2)
    {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("请选择");
        msgBox.setText("选择打开目录");
        QPushButton *btnLook = msgBox.addButton("测试目录",QMessageBox::NoRole);
        QPushButton *btnProject = msgBox.addButton("发布目录",QMessageBox::NoRole);

        //设置默认按钮
        msgBox.setDefaultButton(QMessageBox::Cancel);
        //显示对话框并等待用户相应
        msgBox.exec();

        //判断选择
        if(msgBox.clickedButton() == btnLook)
        {
            QDesktopServices::openUrl(QUrl::fromLocalFile(Paths.at(0)));
        }
        else if(msgBox.clickedButton() == btnProject)
        {
            QDesktopServices::openUrl(QUrl::fromLocalFile(Paths.at(1)));
        }
    }
    else
    {
        showNotification(this,"录入路径太多",300);
    }
}

void MasterWidget::bnt_ExportUlp_clicked()
{
    QFuture<QStringList> future;
    //使用QtConcurrent 在后台线程执行取反
    future= QtConcurrent::run(this,&MasterWidget::ProcessSplitUlpData);
    //监听任务完成信号
    QFutureWatcher<QStringList> *watcher = new QFutureWatcher<QStringList>(this);

    connect(watcher,&QFutureWatcher<QStringList>::finished,[=]()
    {
        QStringList ret = future.result();
        if(!ret.isEmpty())
        {
            int result = QMessageBox::question(this, "是否另存为", "确定保存文件,自动保存到桌面",
                                            QMessageBox::Yes | QMessageBox::No);
            // 根据用户的选择来决定是否继续执行
            if (result != QMessageBox::Yes)
            {
                return; // 如果用户选择 "否"，则退出程序
            }
            //创建工程并回写
            QString fileName = "C:/Users/cg/Desktop/trpee.c";
            QFile NewFile(fileName);
             if(!NewFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
            {
                return;
            }
            QTextStream ts(&NewFile);
            ts.setCodec("UTF-8");
            ts << ret.join('\n');
            NewFile.close();
        }
        watcher->deleteLater();
    });
    watcher->setFuture(future);
}

void MasterWidget::bnt_TestRssi_clicked()
{
    if(btnPartOneGroup->button(TestRssi)->text() == "测试Rssi")
    {
//1.发送下位机切换检测RSSi模式
        int currentRow = 0xFFFF;
        QFuture<QByteArray> future;
        //使用QtConcurrent 在后台线程执行取反
        future= QtConcurrent::run(this,&MasterWidget::changeKeyProcess, currentRow);
        //监听任务完成信号
        QFutureWatcher<QByteArray> *watcher = new QFutureWatcher<QByteArray>(this);

        connect(watcher,&QFutureWatcher<QByteArray>::finished,[=]()
        {
            QByteArray dat = future.result();
            QMetaObject::invokeMethod(m_serialWorker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
            watcher->deleteLater();
        });
        watcher->setFuture(future);
//2.创建处理Excel线程
    // 创建线程和 Worker
    m_thread = new QThread(this);
    m_worker = new excelworker;

    // 将 Worker 移动到线程中
    m_worker->moveToThread(m_thread);

    // 连接信号槽：线程启动 -> 初始化 Excel (只写表头，不保存)
    connect(m_thread, &QThread::started, m_worker, [this](){
        m_worker->initExcel("RealTimeData.xlsx");
    });

    // 连接信号槽：收到数据 -> 写入 Excel
    connect(m_serialWorker, &SerialWorker::SendMsgRssi, m_worker, &excelworker::writeData);
    connect(m_serialWorker, &SerialWorker::SendMsgRssi2, m_worker, &excelworker::writeData2);

    prinwDIGET *target = parentWidget()->findChild<prinwDIGET*>("RssiPrint");
    // 2. 必须判空！
    if (!target) {
        qWarning() << "Error: Cannot find RssiPrint widget!";
        return; // 或者处理错误
    }

//    // 3. 确认连接成功
//    bool connected = connect(m_serialWorker, &SerialWorker::SendMsgRssi,target, &prinwDIGET::updateData);
//    if (!connected)
//    {
//        qWarning() << "Connection failed!";
//    }
//    else
//    {
//        qWarning() << "clear graph!";
//        target->clearPlotData();
//    }

    // 连接信号槽：线程退出 -> 保存并关闭
    connect(m_thread, &QThread::finished, m_worker, &excelworker::saveAndClose);

    // 启动线程
    m_thread->start();
    qDebug() << "Recording started...";
//3.
    btnPartOneGroup->button(TestRssi)->setText("关闭测试RSSI");
    }
    else if(btnPartOneGroup->button(TestRssi)->text() == "关闭测试RSSI")
    {
        if (!m_thread) return;

        qDebug() << "Stopping...";

        // 停止线程（线程收到 quit 后，会自动触发 finished 信号，进而执行 saveAndClose）
        m_thread->quit();
        m_thread->wait(); // 等待线程结束

        m_thread = nullptr;
        m_worker = nullptr;
        qDebug() << "Recording stopped and file saved.";
        btnPartOneGroup->button(TestRssi)->setText("测试Rssi");
    }

}

void MasterWidget::bnt_textEditPartOne_clicked()
{
    textEditPartOne->clear();
}

void MasterWidget::bnt_downloadEROM_clicked()
{

}

void MasterWidget::showToolTip(const QModelIndex &index)
{
    QToolTip::showText(QCursor::pos(),index.data().toString());
}

void MasterWidget::handlerError(const QString &error)
{
    QMessageBox::critical(this,"错误",error);
}

void MasterWidget::handlerDebugRecived(const QString &dat)
{
    if(comwidget->getAssciiFlag())
    {
        QStringList parts = dat.split("\n");
        for (int i= 0; i< parts.size() ;i++)
        {
            textEditPartOne->append(parts.at(i));
        }
    }
    else
    {
        textEditPartOne->append(dat);
    }
}

void MasterWidget::recvSi3933Msg(uint8_t addr, uint8_t value)
{
    QByteArray dat;
    dat.append(static_cast<uint8_t>(EVENT_CODE_LF));
    dat.append(static_cast<uint8_t>(CMD_LF_CONFIG));
    dat.append(addr);
    dat.append(value);
    QMetaObject::invokeMethod(m_serialWorker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
}

void MasterWidget::recvSi3933Command(Enum_Si3933 command)
{
    QByteArray dat;
    dat.append(static_cast<uint8_t>(EVENT_CODE_LF));
    dat.append(static_cast<uint8_t>(CMD_LF_COMMAND));
    dat.append(static_cast<uint8_t>(command));
    QMetaObject::invokeMethod(m_serialWorker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
}

void MasterWidget::recvSi3933ReadRegister(uint8_t index)
{
    QByteArray dat;
    dat.append(static_cast<uint8_t>(EVENT_CODE_LF));
    dat.append(static_cast<uint8_t>(CMD_LF_READRIGSTER));
    dat.append(static_cast<uint8_t>(index));
    QMetaObject::invokeMethod(m_serialWorker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
}

void MasterWidget::RecvSaveTxt(int i)
{
    QString content = textEditPartOne->toPlainText();
    if(content.isEmpty())
    {
        //QMessageBox::information(this,"提示","没有可保存的数据");
        showNotification(this,"没有可保存的数据",300);
        return;
    }
    QString CfilePath =filePath[i];

    QtConcurrent::run([=]()
    {
        QFile file(CfilePath);
        if(file.open(QIODevice::WriteOnly |
                     QIODevice::Truncate |
                     QIODevice::Text))
        {
            QTextStream out(&file);
            out << content;
            file.close();
            QMetaObject::invokeMethod(this, [=]()
            {
                //QMessageBox::information(this,"完成","文件已成功保存!");
                showNotification(this,"文件已成功保存",300);
                textEditPartOne->clear();
            },Qt::QueuedConnection);           
        }
        else
        {
            QMetaObject::invokeMethod(this,[=]()
            {
                //QMessageBox::critical(this,"错误","无法打开文件进行写入。");
                showNotification(this,"无法打开文件进行写入。",300);
            });
        }
    });
}

void MasterWidget::RecvTxtCompare()
{
    emit sendCompare(filePath.at(0),filePath.at(1));
}

void MasterWidget::recvSaveOpareUlp()
{
//    SplitUlpData();
    QFuture<void> future;
    //使用QtConcurrent 在后台线程执行取反
    future= QtConcurrent::run(this,&MasterWidget::SplitUlpData);
    //监听任务完成信号
    QFutureWatcher<void> *watcher = new QFutureWatcher<void>(this);

    connect(watcher,&QFutureWatcher<void>::finished,[=]()
    {
        watcher->deleteLater();
    });
    watcher->setFuture(future);
}

void MasterWidget::SplitrowUlpData(QStringList filePaths)
{
    qDebug() << filePaths.at(0);
}

void MasterWidget::clearTableWidget()
{
    int rowCount = tableWidgetPartOne->rowCount();
    if(rowCount > 0)
    {
        //从最后一行开始删除
        for (int i = rowCount -1; i >= 0; --i)
        {
            tableWidgetPartOne->removeRow(i);
        }
    }
}

void MasterWidget::adjustTableColumns()
{
    // 遍历每一列
    for (int col = 0; col < tableWidgetPartOne->columnCount(); ++col)
    {
        int maxLen = 0;

        // 遍历该列的每一行，计算最长的内容长度
        for (int row = 0; row < tableWidgetPartOne->rowCount(); ++row)
        {
            QTableWidgetItem* item = tableWidgetPartOne->item(row, col);
            if (item && !item->text().isEmpty())
            {
                int len = item->text().length();
                if (len > maxLen)
                {
                    maxLen = len;
                }
            }
        }

        // 设置列宽（可以根据需要调整比例，比如每个字符占 8 像素）
        tableWidgetPartOne->setColumnWidth(col, std::max(maxLen * 9, 100));  // 最小宽度设为 100
    }
}

void MasterWidget::tableAppendOneRow(QString ProjectName, QString MODULATION, QString ENCODING, QString BAUDRATE, QString HEADFILEPATH, QString DESCRIBE)
{
    //1.获取当前行数
    int count = tableWidgetPartOne->rowCount();
    //2.设置行数
    tableWidgetPartOne->setRowCount(count+1);

   //3.填充数据
    QTableWidgetItem *ProjectNameItem = new QTableWidgetItem(ProjectName);
    QTableWidgetItem *MODULATIONItem = new QTableWidgetItem(MODULATION);
    QTableWidgetItem *ENCODINGItem = new QTableWidgetItem(ENCODING);
    QTableWidgetItem *BAUDRATEItem = new QTableWidgetItem(BAUDRATE);
    QTableWidgetItem *HEADFILEPATHItem = new QTableWidgetItem(HEADFILEPATH);
    QTableWidgetItem *DESCRIBEItem = new QTableWidgetItem(DESCRIBE);

    ProjectNameItem->setTextAlignment(Qt::AlignCenter);
    MODULATIONItem->setTextAlignment(Qt::AlignCenter);
    ENCODINGItem->setTextAlignment(Qt::AlignCenter);
    BAUDRATEItem->setTextAlignment(Qt::AlignCenter);
    HEADFILEPATHItem->setTextAlignment(Qt::AlignCenter);
    DESCRIBEItem->setTextAlignment(Qt::AlignCenter);

    tableWidgetPartOne->setItem(count,0,ProjectNameItem);
    tableWidgetPartOne->setItem(count,1,MODULATIONItem);
    tableWidgetPartOne->setItem(count,2,ENCODINGItem);
    tableWidgetPartOne->setItem(count,3,BAUDRATEItem);
    tableWidgetPartOne->setItem(count,4,HEADFILEPATHItem);
    tableWidgetPartOne->setItem(count,5,DESCRIBEItem);
}

QByteArray MasterWidget::changeKeyProcess(int currentRow)
{
    // 初始化存储数据的列表
    QStringList rowData;
    if(currentRow != 0xFFFF)
    {
        // 遍历该行的所有列
        for (int col = 0; col < tableWidgetPartOne->columnCount(); ++col)
        {
            QTableWidgetItem* item = tableWidgetPartOne->item(currentRow, col);
            if (item != nullptr)
            {
                rowData << item->text();
            }
            else
            {
                // 处理空单元格的情况，比如插入空白字符串
                rowData << "";
            }
        }
    }
    else//测试Rssi模式
    {
        // 遍历该行的所有列
        for (int col = 0; col < tableWidgetPartOne->columnCount(); ++col)
        {
            QTableWidgetItem* item = tableWidgetPartOne->item(2, col);
            if (item != nullptr)
            {
                rowData << item->text();
            }
            else
            {
                // 处理空单元格的情况，比如插入空白字符串
                rowData << "";
            }
        }
    }
    QByteArray dat;
    //1.获取多少中调制信号,一般只有一种
    QStringList ModulatPart = rowData[1].split(",",Qt::SkipEmptyParts);
    int ModulatCount = ModulatPart.count();
    //2.获取多少种编码方式，一般只有一种
    QStringList CodePart = rowData[2].split(",",Qt::SkipEmptyParts);
    int CodeCount = CodePart.count();
    //2.获取多少种波特率
    QStringList baudPart = rowData[3].split(",",Qt::SkipEmptyParts);
    int baudCount = baudPart.count();
    //3.获取多少种路径
    QStringList filePathPat = rowData[4].split(",",Qt::SkipEmptyParts);
    int filePathCount = filePathPat.count();
    //重点波特率个数和路径必须一致
    if(filePathCount == baudCount)
    {
        dat.append(static_cast<uint8_t>(EVETN_CODE_KEYCODE));//钥匙功能码
        dat.append(static_cast<uint8_t>(CMD_KEYCODE_CONFIG));//配置命令码
        /*这里完成工程号和下位机的转换*/
        int index = ProjectVal.indexOf(rowData[0]);
        if(currentRow != 0xFFFF)
        {
            if (index != -1)
            {
                qDebug() << "Found at index:" << index;
                dat.append(static_cast<uint8_t>(index));
            }
            else
            {
                qDebug() << "Not found.";
                dat.append(static_cast<uint8_t>(0x00));
            }
        }
        else
        {
            dat.append(static_cast<uint8_t>(0xFF));
        }
        //变频或者变波特率个数
        dat.append(static_cast<uint8_t>(baudCount));

        //调制信号的只写一种，表示变频调制信号不变，多种必须写齐全
        if(ModulatCount == 1 || ModulatCount == baudCount)
        {
            if(ModulatCount == 1)
            {
                for (int i = 0; i < baudCount; i++)
                {
                    if(ModulatPart[0] == "FSK")
                    {
                        dat.append(static_cast<uint8_t>(0x00));
                    }
                    else if(ModulatPart[0] == "ASK")
                    {
                        dat.append(static_cast<uint8_t>(0x00));
                    }
                    else
                    {
                        return nullptr;
                    }
                }
            }
            else
            {
                foreach(const QString &modulatStr,ModulatPart)
                {
                    if(modulatStr == "FSK")
                    {
                        dat.append(static_cast<uint8_t>(0x00));
                    }
                    else if(modulatStr == "ASK")
                    {
                        dat.append(static_cast<uint8_t>(0x01));
                    }
                    else
                    {
                        return nullptr;
                    }
                }
            }
        }
        else
        {
            handlerError("调制格式有问题");
        }

        //编码信号的只写一种，表示变频编码信号不变，多种必须写齐全
        if(CodeCount == 1 || CodeCount == baudCount)
        {
            if(CodeCount == 1)
            {
                for (int i = 0; i < baudCount; i++)
                {
                    if(CodePart[0] == "Manchester")
                    {
                        dat.append(static_cast<uint8_t>(0x00));
                    }
                    else if(CodePart[0] == "NRZ")
                    {
                        dat.append(static_cast<uint8_t>(0x01));
                    }
                    else
                    {
                        return nullptr;
                    }
                }
            }
            else
            {
                foreach(const QString &codeStr,CodePart)
                {
                    if(codeStr == "Manchester")
                    {
                        dat.append(static_cast<uint8_t>(0x00));
                    }
                    else if(codeStr == "NRZ")
                    {
                        dat.append(static_cast<uint8_t>(0x01));
                    }
                    else
                    {
                        return nullptr;
                    }
                }
            }
        }
        else
        {
            handlerError("编码格式有问题");
        }
        //加载波特率数组
        foreach(const QString &tmpBuad,baudPart)
        {
            dat.append(static_cast<uint8_t>(tmpBuad.toInt() >> 8 & 0xff));
            dat.append(tmpBuad.toInt() & 0xff);
        }
        foreach(const QString &tmpFilePath,filePathPat)
        {
            fileOperation fileOpt;
            QList<QByteArray>tmpBuf;
            fileOpt.processFile(tmpFilePath,tmpBuf);
            for (int i = 0; i < tmpBuf.size(); ++i)
            {
                qDebug() << tmpBuf[i].size();
                // 将当前 QByteArray 转换为十六进制字符串并追加到 buf
                dat.append(tmpBuf[i]);
            }
        }
    }
    return dat;
}

QByteArray MasterWidget::TestPKEProcess(int currentRow)
{
    QByteArray dat;
    QString pkeText;
    dat.append(static_cast<uint8_t>(EVETN_CODE_KEYCODE));//钥匙功能码
    dat.append(static_cast<uint8_t>(CMD_KEYCODE_PKETEST));//测试PKE
    int ID = tableWidgetPartOne->item(currentRow, 0)->text().toInt();
    switch (ID)
    {
        case 7291:
            dat.append(static_cast<uint8_t>(0x00));
        break;

        case 2943:
            dat.append(static_cast<uint8_t>(0x01));
        break;

        case 2465:
            dat.append(static_cast<uint8_t>(0x02));
        break;

        case 3611:
            dat.append(static_cast<uint8_t>(0x03));
         break;

        case 3721:
            dat.append(static_cast<uint8_t>(0x04));
        break;
        case 9251:
            dat.append(static_cast<uint8_t>(0x05));
        break;
        case 2512:
            dat.append(static_cast<uint8_t>(0x06));
        break;
        case 3243:
            dat.append(static_cast<uint8_t>(0x07));
        break;
        case 3189:
            dat.append(static_cast<uint8_t>(0x08));
        break;
        case 2492:
            dat.append(static_cast<uint8_t>(0x09));
        break;
        case 3099:
            dat.append(static_cast<uint8_t>(0x0a));
        break;
        case 5803:
            dat.append(static_cast<uint8_t>(0x0b));
        break;
        case 2674:
            dat.append(static_cast<uint8_t>(0x0c));
        break;
        case 6437:
            dat.append(static_cast<uint8_t>(0x0d));
        break;
        case 9133:
            dat.append(static_cast<uint8_t>(0x0e));
        break;
        default:
            dat.append(static_cast<uint8_t>(0x00));
        break;
    }
    //最后一列
    int lastCol = tableWidgetPartOne->columnCount() - 1;
    QTableWidgetItem* item = tableWidgetPartOne->item(currentRow, lastCol);
    if (item != nullptr)
    {
        pkeText = item->text();
    }
    else
    {
        // 处理空单元格的情况，比如插入空白字符串
        return nullptr;
    }

    QStringList rowPart = pkeText.split(",",Qt::SkipEmptyParts);
    if(rowPart.count() != 4)
        return nullptr;
 //1.调试方式
    if(rowPart.at(0) == "FSK")
    {
        dat.append(static_cast<uint8_t>(0x00));
    }
    else if(rowPart.at(0) == "ASK")
    {
        dat.append(static_cast<uint8_t>(0x01));
    }
    else
    {
        return nullptr;
    }
//2.编码方式
    if(rowPart.at(1) == "Manchester")
    {
        dat.append(static_cast<uint8_t>(0x00));
    }
    else if(rowPart.at(1) == "NRZ")
    {
        dat.append(static_cast<uint8_t>(0x01));
    }
    else
    {
        return nullptr;
    }

//3.波特率
    dat.append(static_cast<uint8_t>(rowPart.at(2).toInt() >> 8 & 0xff));
    dat.append(rowPart.at(2).toInt() & 0xff);

//4.PKE文件
    fileOperation fileOpt;
    QList<QByteArray>tmpBuf;
    fileOpt.processFile(rowPart.at(3),tmpBuf);
    for (int i = 0; i < tmpBuf.size(); ++i)
    {
        qDebug() << tmpBuf[i].size();
        // 将当前 QByteArray 转换为十六进制字符串并追加到 buf
        dat.append(tmpBuf[i]);
    }
    return dat;
}

void MasterWidget::SplitUlpData()
{
    QStringList UlpDat;
    QString content = textEditPartOne->toPlainText();
    if(content.isEmpty())
    {
        //QMessageBox::information(this,"提示","没有可保存的数据");
        showNotification(this,"没有可保存的数据",300);
        return;
    }
    QStringList lines = content.split('\n');
    foreach (QString line, lines)
    {
        QStringList parts = line.split(':');
        if(parts.at(1).toInt() == 160)
        {
            QStringList dat = parts.at(2).split(' ');
            if(dat.length() == 21)
            {
                QString str;
                for(int i = 1;i < 17;i++)
                {
                    str.append(dat.at(i));
                    if(i % 4 == 0)
                    {
                        UlpDat.append(str);
                        str.clear();
                    }
                }
            }
        }
    }
    //controlwidget->showUlpData(UlpDat);
    if(!UlpDat.isEmpty())
        QMetaObject::invokeMethod(controlwidget,"showUlpData",Qt::QueuedConnection,Q_ARG(const QStringList,UlpDat));
}
#include <QtGlobal>
#include <QtEndian>
QStringList MasterWidget::ProcessSplitUlpData()
{
    QStringList ret;
    QMap<uint16_t,uint32_t> map;
    QString text = textEditPartOne->toPlainText();
    if(text.isEmpty())
    {
//        //QMessageBox::information(this,"提示","没有可保存的数据");
//        showNotification(this,"没有可保存的数据",300);
        return ret;
    }
    QStringList lines = text.split('\n');
//    QStringList lines;
//    lines.append("LF_RECV_BITS: 176 :4D 80 00 80 00 7D B2 16 80 00 00 00 00 00 00 00 00 00 00 D4 C0 A6");
//    lines.append("LF_RECV_BITS: 176 :4D 80 40 8B 00 45 6C 73 29 00 00 00 00 00 00 00 00 00 00 D4 A1 5A");
    ret.append("#include \"types.h\"");
    ret.append("#include \"defs.h\"");


    ret.append("#if   defined(HT2E_INIT)");
    ret.append("#elif defined(HT3_INIT)");
    ret.append("#elif defined(HTPRO_INIT)");
    ret.append("#elif defined(HTAES_INIT)");
    ret.append("#elif defined(GENERIC_TRANSPONDER)");
    ret.append("#elif defined(ULPEE_DELIVERY_DEFAULTS)");
    ret.append("#else");
    ret.append("#warning \"No initialization of transponder related ULPEE memory selected.\"");
    ret.append("#endif");
    ret.append("#define LFTEN  0x00000001");
    ret.append("#define LFTDIS 0x00000000");
    uint16_t page;
    uint32_t page1ff;
    foreach (QString line, lines)
    {
        QStringList parts = line.split(':');
        if(parts.at(1).toInt() == 160 || parts.at(1).toInt() == 176)
        {
            QByteArray data = QByteArray::fromHex(parts.at(2).toLatin1());
            if(parts.at(1).toInt() == 160)
            {
                // 2. 转换数据
                if((data.at(0) == 0x25 || data.at(0) == 0x26 || data.at(0) == 0x27 || data.at(0) == 0x28 || data.at(0) == 0x29
                    || data.at(0) == 0x2A || data.at(0) == 0x2B || data.at(0) == 0x2C) || (data.at(0) == 0x73 || data.at(0) == 0x74)
                    || /*对拷*/(data.at(0) == 0x75 || data.at(0) == 0x76))
                {
                    if(0x25 == data.at(0) || 0x73 == data.at(0) || 0x75 == data.at(0))
                    {
                        page = 0;
                    }
                    for(uint8_t i = 0; i < 4; i++)
                    {
                        uint32_t val = 0;
                        // 关键：(quint8) 强制转换，确保是 0-255 的无符号数，而不是 -128~127 的有符号数
                        val |= (static_cast<quint32>(static_cast<quint8>(data[4*i+1])) << 24);
                        val |= (static_cast<quint32>(static_cast<quint8>(data[4*i+2])) << 16);
                        val |= (static_cast<quint32>(static_cast<quint8>(data[4*i+3])) << 8);
                        val |= (static_cast<quint32>(static_cast<quint8>(data[4*i+4])));
                        map.insert(page,val);
                        //ret.append(QString("ulp32_t  chess_storage(ULP:0x%1) EE_PAGE%1 =").arg(page,0,16,QChar('0')) + QString("0x%1").arg(val, 8, 16, QChar('0')).toLower()+";");
                        if(page == 0)
                        {
                            page1ff = val;
                        }
                        page++;
                    }
                }
            }
            else
            {
                if(data.at(0) == 0x4D)
                {
                    if(data.at(18) != 0x01 && data.at(18) != 0x06 && data.at(18) != 0x0e)
                    {
                        uint16_t addr = 0;
                        addr |= static_cast<quint16>(static_cast<quint8>(data.at(4))) << 8;
                        addr |= static_cast<quint16>(static_cast<quint8>(data.at(3)));

                        uint32_t val = 0;
                         // 关键：(quint8) 强制转换，确保是 0-255 的无符号数，而不是 -128~127 的有符号数
                         val |= (static_cast<quint32>(static_cast<quint8>(data[5])) << 24);
                         val |= (static_cast<quint32>(static_cast<quint8>(data[6])) << 16);
                         val |= (static_cast<quint32>(static_cast<quint8>(data[7])) << 8);
                         val |= (static_cast<quint32>(static_cast<quint8>(data[8])));
                         map.insert(addr,val);
                    }
                }
            }
        }
    }
    for(const auto& key : map.keys())
    {
        ret.append(QString("ulp32_t  chess_storage(ULP:0x%1) EE_PAGE%1 =").arg(key,0,16,QChar('0')) + QString("0x%1").arg(map[key], 8, 16, QChar('0')).toLower()+";");
    }

    QString tmp1 = "ulp32_t  chess_storage(ULP:0x1FF) EE_PAGE1FF = " + QString("0x%1").arg(page1ff, 8, 16, QChar('0')).toLower()+";";
    ret.append(tmp1);
    ret.append("ulp32_t  chess_storage(ULP:0x3D0) ULP_3D0 = 0x00000090;");
    ret.append("/*LF_HF_CONFIG */");
    ret.append("ulp32_t  chess_storage(ULP:0x3D1) Warmboot = 0x00000000;");
    ret.append("/*EROM写入权限*/");
    ret.append("ulp32_t  chess_storage(ULP:0x3D3) Jurisdiction = 0x00000080;");
    ret.append("ulp32_t  chess_storage(ULP:0x3D4) ULP_3D4 = 0x00007444;");
    return ret;
}

QStringList MasterWidget::mockdatabaseData()
{
    QStringList data;
    data << "11122" << "22333" << "55555" << "44444" << "66666" << "888888" << "55667";
    m_listWidget->loadProjectFromBackend(data);
}
