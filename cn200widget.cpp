#include "cn200widget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDebug>

CN200Widget::CN200Widget(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupSlots();
}

void CN200Widget::bnt_addtableRow_clicked()
{
    tableAppendOneRow(NULL, NULL, NULL, NULL, NULL,
                      NULL, NULL, NULL, NULL, NULL,
                      NULL, NULL, NULL, NULL, NULL,
                      NULL, NULL, NULL);
}

void CN200Widget::setupUI()
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setContentsMargins(10,10,10,10);


    //②数据库操作栏
    QVBoxLayout *btnLayout = new QVBoxLayout();

    btn_check = new QPushButton();
    btn_check->setText("查询数据库");
    btnLayout->addWidget(btn_check);

    btn_addCow = new QPushButton();
    btn_addCow->setText("添加一行");
    btnLayout->addWidget(btn_addCow);

    btn_add = new QPushButton();
    btn_add->setText("增加工程");
    btnLayout->addWidget(btn_add);

    btn_xiugai = new QPushButton();
    btn_xiugai->setText("修改");
    btnLayout->addWidget(btn_xiugai);

    btn_del = new QPushButton();
    btn_del->setText("删除工程");
    btnLayout->addWidget(btn_del);

    layout->addLayout(btnLayout,2);

    //③tablewidget
    tableWidget = new QTableWidget(this);
    tableWidget->setFont(QFont("Microsoft YaHei",9));
    tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    //设置间隔变色
    tableWidget->setAlternatingRowColors(true);//隔行变色
    //ui->tableWidget->setPalette(QPalette(QColor()))
    tableWidget->setPalette(QPalette(Qt::gray));

    tableWidget->setStyleSheet("QTableView::item:selected { background-color:#0078D7; color:white;}");
    //鼠标悬停在单元格显示提示内容
    //启用鼠标跟踪功能
    tableWidget->setMouseTracking(true);

    QStringList headerList;
    headerList  << "工程名" << "调制方式" << "编码方式" << "波特率"
                << "数据长度" << "前导码步数" << "HT0" << "LT0"
                << "HT1" << "LT1" << "HT2" << "LT2"
                << "HT3" << "LT3"<< "HT4" << "LT4"
                << "头文件" << "工程路径"
                   ;

    tableWidget->setColumnCount(headerList.size());
    tableWidget->setHorizontalHeaderLabels(headerList);

    layout->addWidget(tableWidget,15);
}

void CN200Widget::setupSQL()
{
    db1 = new sqliteDb();
    QString db1Path = "D:\\chenrufu_manger\\SVN_K2\\crf\\TestTool\\CG-TestTool\\db";
    db1->setDbDir(db1Path);
    if(!db1->reOpenSql("CN200_Key"))//返回false则创建sql
    {
        db1->creatDbFile("CN200_Key");
        if(!db1->reOpenSql("CN200_Key"))
        {
            qDebug() << "打开数据库失败";
            return;
        }
        //新建表
        if(!db1->queryExec("CN200_Key","CREATE TABLE keyMsg("
                         " ProjectName    INT PRIMARY KEY       NOT NULL,"
                         " MODULATION     VARCHAR(20) NOT NULL,"
                         " ENCODING       VARCHAR(20) NOT NULL,"
                         " BAUDRATE       INT NOT NULL,"
                         " FRAMELEN       INT NOT NULL,"
                         " PREADSTEP      INT NOT NULL,"
                         " STEPHIGH0      INT NOT NULL,"
                         " STEPHIGL0      INT NOT NULL,"
                         " STEPHIGH1      INT NOT NULL,"
                         " STEPHIGL1      INT NOT NULL,"
                         " STEPHIGH2      INT NOT NULL,"
                         " STEPHIGL2      INT NOT NULL,"
                         " STEPHIGH3      INT NOT NULL,"
                         " STEPHIGL3      INT NOT NULL,"
                         " STEPHIGH4      INT NOT NULL,"
                         " STEPHIGL4      INT NOT NULL,"
                         " HEADFILEPATH   VARCHAR(1024) NOT NULL,"
                         " ProjectPath    VARCHAR(1024) NOT NULL"
                         ");"))
        {
            qDebug() << db1->getErrorSql();
            return;
        }
        qDebug() << "创建CN200表成功";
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
    QList<QHash<QString,QString>> data;
    QHash<QString,QString> getHash;
    if(!db1->getData("keyMsg",data))
    {
        qDebug() << db1->getErrorSql();
        return;
    }

    db1->commit();//结束事务
}

void CN200Widget::setupSlots()
{
    connect(btn_addCow,&QPushButton::clicked,this,&CN200Widget::bnt_addtableRow_clicked);
}

void CN200Widget::tableAppendOneRow(QString ProjectName, QString MODULATION, QString ENCODING, QString BAUDRATE,
                                    QString FRAMELEN, QString PREADSTEP, QString STEPHIGH0, QString STEPHIGL0,
                                    QString STEPHIGH1, QString STEPHIGL1, QString STEPHIGH2, QString STEPHIGL2,
                                    QString STEPHIGH3, QString STEPHIGL3, QString STEPHIGH4, QString STEPHIGL4,
                                    QString HEADFILEPATH, QString ProjectPath)
{
    //1.获取当前行数
    int count = tableWidget->rowCount();
    //2.设置行数
    tableWidget->setRowCount(count+1);

   //3.填充数据
    QTableWidgetItem *ProjectNameItem = new QTableWidgetItem(ProjectName);
    QTableWidgetItem *MODULATIONItem = new QTableWidgetItem(MODULATION);
    QTableWidgetItem *ENCODINGItem = new QTableWidgetItem(ENCODING);
    QTableWidgetItem *BAUDRATEItem = new QTableWidgetItem(BAUDRATE);
    QTableWidgetItem *FRAMELENItem = new QTableWidgetItem(FRAMELEN);

    QTableWidgetItem *PREADSTEPItem = new QTableWidgetItem(PREADSTEP);
    QTableWidgetItem *STEPHIGH0Item = new QTableWidgetItem(STEPHIGH0);
    QTableWidgetItem *STEPHIGL0Item = new QTableWidgetItem(STEPHIGL0);
    QTableWidgetItem *STEPHIGH1Item = new QTableWidgetItem(STEPHIGH1);
    QTableWidgetItem *STEPHIGL1Item = new QTableWidgetItem(STEPHIGL1);

    QTableWidgetItem *STEPHIGH2Item = new QTableWidgetItem(STEPHIGH2);
    QTableWidgetItem *STEPHIGL2Item = new QTableWidgetItem(STEPHIGL2);
    QTableWidgetItem *STEPHIGH3Item = new QTableWidgetItem(STEPHIGH3);
    QTableWidgetItem *STEPHIGL3Item = new QTableWidgetItem(STEPHIGL3);

    QTableWidgetItem *STEPHIGH4Item = new QTableWidgetItem(STEPHIGH4);
    QTableWidgetItem *STEPHIGL4Item = new QTableWidgetItem(STEPHIGL4);


    QTableWidgetItem *HEADFILEPATHItem = new QTableWidgetItem(HEADFILEPATH);
    QTableWidgetItem *ProjectPathItem = new QTableWidgetItem(ProjectPath);

    ProjectNameItem->setTextAlignment(Qt::AlignCenter);
    MODULATIONItem->setTextAlignment(Qt::AlignCenter);
    ENCODINGItem->setTextAlignment(Qt::AlignCenter);
    BAUDRATEItem->setTextAlignment(Qt::AlignCenter);

    FRAMELENItem->setTextAlignment(Qt::AlignCenter);
    PREADSTEPItem->setTextAlignment(Qt::AlignCenter);

    STEPHIGH0Item->setTextAlignment(Qt::AlignCenter);
    STEPHIGL0Item->setTextAlignment(Qt::AlignCenter);
    STEPHIGH1Item->setTextAlignment(Qt::AlignCenter);
    STEPHIGL1Item->setTextAlignment(Qt::AlignCenter);

    STEPHIGH2Item->setTextAlignment(Qt::AlignCenter);
    STEPHIGL2Item->setTextAlignment(Qt::AlignCenter);
    STEPHIGH3Item->setTextAlignment(Qt::AlignCenter);
    STEPHIGL3Item->setTextAlignment(Qt::AlignCenter);

    STEPHIGH4Item->setTextAlignment(Qt::AlignCenter);
    STEPHIGL4Item->setTextAlignment(Qt::AlignCenter);

    HEADFILEPATHItem->setTextAlignment(Qt::AlignCenter);
    ProjectPathItem->setTextAlignment(Qt::AlignCenter);


    tableWidget->setItem(count,0,ProjectNameItem);
    tableWidget->setItem(count,1,MODULATIONItem);
    tableWidget->setItem(count,2,ENCODINGItem);
    tableWidget->setItem(count,3,BAUDRATEItem);
    tableWidget->setItem(count,4,FRAMELENItem);
    tableWidget->setItem(count,5,PREADSTEPItem);

    tableWidget->setItem(count,6,STEPHIGH0Item);
    tableWidget->setItem(count,7,STEPHIGL0Item);
    tableWidget->setItem(count,8,STEPHIGH1Item);
    tableWidget->setItem(count,9,STEPHIGL1Item);
    tableWidget->setItem(count,10,STEPHIGH2Item);
    tableWidget->setItem(count,11,STEPHIGL2Item);
    tableWidget->setItem(count,12,STEPHIGH3Item);
    tableWidget->setItem(count,13,STEPHIGL3Item);
    tableWidget->setItem(count,14,STEPHIGH4Item);
    tableWidget->setItem(count,15,STEPHIGL4Item);

    tableWidget->setItem(count,16,HEADFILEPATHItem);
    tableWidget->setItem(count,17,ProjectPathItem);
}

void CN200Widget::bnt_sqladd_clicked()
{
    int currentRow = tableWidget->currentRow();
    if (currentRow != -1)
    {
        // 初始化存储数据的列表
        QStringList rowData;
        // 遍历该行的所有列
        for (int col = 0; col < tableWidget->columnCount(); ++col)
        {
            QTableWidgetItem* item = tableWidget->item(currentRow, col);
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
        db1->transaction();//开启事务
        QHash<QString,QString>addHash;
        addHash["ProjectName"] = rowData[0];
        addHash["MODULATION"] = rowData[1];
        addHash["ENCODING"] = rowData[2];
        addHash["BAUDRATE"] = rowData[3];
        addHash["FRAMELEN"] = rowData[4];
        addHash["PREADSTEP"] = rowData[5];

        addHash["STEPHIGH0"] = rowData[6];
        addHash["STEPHIGL0"] = rowData[7];
        addHash["STEPHIGH1"] = rowData[8];
        addHash["STEPHIGL1"] = rowData[9];
        addHash["STEPHIGH2"] = rowData[10];
        addHash["STEPHIGL2"] = rowData[11];
        addHash["STEPHIGH3"] = rowData[12];
        addHash["STEPHIGL3"] = rowData[13];
        addHash["STEPHIGH4"] = rowData[14];
        addHash["STEPHIGL4"] = rowData[15];
        addHash["HEADFILEPATH"] = rowData[16];
        addHash["ProjectPath"] = rowData[17];

        if(!db1->addData("keyMsg",addHash))
        {
            qDebug() << db1->getErrorSql();
        }
        else
        {

        }
         db1->commit();//结束事务
    }
    else
    {
//        QMessageBox::warning(this,"警告","请选择某一行");
    }
}
