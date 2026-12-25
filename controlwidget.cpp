#include "controlwidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QShortcut>
#include "externtool.h"
#include "Variable.h"
#include <QDebug>
#include <QButtonGroup>
#include <QFutureWatcher>
#include <QtConcurrent/QtConcurrentRun>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QMessageBox>
#include <QTextCursor>
#include <QTextCharFormat>
#include <QTextBlock>
controlWidget::controlWidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupSlots();
    setupShortcut();
    setAcceptDrops(true);
}

void controlWidget::dragEnterEvent(QDragEnterEvent *event)
{
    //检查拖拽内容是否包含URL(文件路径)
    if(event->mimeData()->hasUrls())
    {
        //获取拖拽的文件列表
        QList<QUrl> urls = event->mimeData()->urls();
        bool hasValidFile = false;

        //检查是否有有效的.h文件
        foreach(const QUrl &url , urls)
        {
            QString filePath = url.toLocalFile();
            if(filePath.endsWith(".c", Qt::CaseInsensitive))
            {
                hasValidFile = true;
                break;
            }
        }
        if(hasValidFile)
        {
            //接收拖拽操作
            event->acceptProposedAction();
            return;
        }
    }
    QWidget::dropEvent(event);
}
//重写拖拽释放事件 - 处理实际文件拖拽
void controlWidget::dropEvent(QDropEvent *event)
{
    //检查是否有URl数据
    if(event->mimeData()->hasUrls())
    {
        //获取拖拽的文件列表
        QList<QUrl> urls = event->mimeData()->urls();
        QStringList filePaths;
        //收集所有有效的.h文件路径
        foreach(const QUrl &url , urls)
        {
            QString filePath = url.toLocalFile();
            if(filePath.endsWith(".c",Qt::CaseInsensitive))
            {
                filePaths.append(filePath);
            }
        }
        if(!filePaths.isEmpty())
        {
            //发送信号通知数据已拖拽
            QFuture<void> future;
            //使用QtConcurrent 在后台线程执行取反
            future= QtConcurrent::run(this,&controlWidget::SplitrowUlpData,filePaths);
            //监听任务完成信号
            QFutureWatcher<void> *watcher = new QFutureWatcher<void>(this);

            connect(watcher,&QFutureWatcher<void>::finished,[=]()
            {
                watcher->deleteLater();
            });
            watcher->setFuture(future);
        }
        else
        {
            QMessageBox::warning(this,"文件类型错误",
                                 "请拖拽.h文件！");
        }
    }
}

void controlWidget::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    //分区1
//
    convertGroupBox = new QGroupBox(this);
    convertGroupBox->setTitle("转换区");
    QHBoxLayout *convertLayout = new QHBoxLayout(convertGroupBox);

    ptextEdit_input = new QPlainTextEdit(convertGroupBox);
    convertLayout->addWidget(ptextEdit_input,4);
//
    QVBoxLayout *chooseLayout = new QVBoxLayout(convertGroupBox);

    rbt_xor = new QRadioButton(convertGroupBox);
    rbt_xor->setText("XOR");
    chooseLayout->addWidget(rbt_xor);

    rbt_negation = new QRadioButton(convertGroupBox);
    rbt_negation->setText("取反");
    chooseLayout->addWidget(rbt_negation);

    rbt_negationAxor = new QRadioButton(convertGroupBox);
    rbt_negationAxor->setText("取反 + XOR");
    chooseLayout->addWidget(rbt_negationAxor);

    rbt_split1 = new QRadioButton(convertGroupBox);
    rbt_split1->setText("分离#,=后面的数据");
    rbt_split1->setChecked(true);
    chooseLayout->addWidget(rbt_split1);

    rbt_split2= new QRadioButton(convertGroupBox);
    rbt_split2->setText("分离{}内数据");
    rbt_split2->setChecked(false);
    chooseLayout->addWidget(rbt_split2);

    rbt_convert7C10 = new QRadioButton(convertGroupBox);
    rbt_convert7C10->setText("转化7C10格式");
    rbt_convert7C10->setChecked(false);
    chooseLayout->addWidget(rbt_convert7C10);

    rbt_convertAarr = new QRadioButton(convertGroupBox);
    rbt_convertAarr->setText("转成数组");
    rbt_convertAarr->setChecked(false);
    chooseLayout->addWidget(rbt_convertAarr);

    convertLayout->addLayout(chooseLayout,1);

//
    ptextEdit_output = new QPlainTextEdit(convertGroupBox);
    convertLayout->addWidget(ptextEdit_output,4);

    mainLayout->addWidget(convertGroupBox,6);

    //分区2
    fileGroupBox = new QGroupBox(this);
    fileGroupBox->setTitle("文件操作");

    QVBoxLayout *fileLayout = new QVBoxLayout(fileGroupBox);
//
   QHBoxLayout *fileSaveLayout = new QHBoxLayout(fileGroupBox);
   bt_save1Txt = new QPushButton(fileGroupBox);
   bt_save1Txt->setText("1.txt");
   fileSaveLayout->addWidget(bt_save1Txt);

   bt_save2Txt = new QPushButton(fileGroupBox);
   bt_save2Txt->setText("2.txt");
   fileSaveLayout->addWidget(bt_save2Txt);

   bt_compare = new QPushButton(fileGroupBox);
   bt_compare->setText("对比");
   fileSaveLayout->addWidget(bt_compare);

   fileLayout->addLayout(fileSaveLayout,2);

   //ulp比较
   QVBoxLayout *CompareLayout = new QVBoxLayout(fileGroupBox);
   //两个plainedit采用水平布局
   QHBoxLayout *ulpLayout = new QHBoxLayout();
   ptextEdit_ulp1 = new QPlainTextEdit(fileGroupBox);
   ptextEdit_ulp2 = new QPlainTextEdit(fileGroupBox);
   shareScrolBar = new QScrollBar(fileGroupBox);
   ptextEdit_ulp1->verticalScrollBar()->setParent(nullptr);
   ptextEdit_ulp1->setVerticalScrollBar(shareScrolBar);
   ptextEdit_ulp2->verticalScrollBar()->setParent(nullptr);
   ptextEdit_ulp2->setVerticalScrollBar(shareScrolBar);
   ulpLayout->addWidget(ptextEdit_ulp1);
   //ulpLayout->addWidget(shareScrolBar);
   ulpLayout->addWidget(ptextEdit_ulp2);
   CompareLayout->addLayout(ulpLayout,8);

   bt_saveUlp = new QPushButton(fileGroupBox);
   bt_saveUlp->setText("解析ULP");
   CompareLayout->addWidget(bt_saveUlp,2);
   fileLayout->addLayout(CompareLayout,8);

   mainLayout->addWidget(fileGroupBox,4);
}

void controlWidget::setupSlots()
{
    connect(bt_save1Txt,&QPushButton::clicked,this,&controlWidget::bt_save1Txt_clicked);
    connect(bt_save2Txt,&QPushButton::clicked,this,&controlWidget::bt_save2Txt_clicked);
    connect(bt_compare,&QPushButton::clicked,this,&controlWidget::bt_compare_clicked);
    connect(ptextEdit_input,&QPlainTextEdit::textChanged,this,&controlWidget::ptextEdit_input_TextChange);
    group = new QButtonGroup(this);
    group->addButton(rbt_xor,1);
    group->addButton(rbt_negation,2);
    group->addButton(rbt_negationAxor,3);
    group->addButton(rbt_split1,4);
    group->addButton(rbt_split2,5);
    group->addButton(rbt_convert7C10,6);
    connect(group,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&controlWidget::onRadioButtonClicked);
    connect(bt_saveUlp,&QPushButton::clicked,this,&controlWidget::bt_saveUlp_clicked);
    connect(ptextEdit_ulp1,&QPlainTextEdit::textChanged,this,&controlWidget::ptextEdit_ulp1_TextChange);
}

void controlWidget::setupShortcut()
{

}

void controlWidget::bt_save1Txt_clicked()
{
    emit SendsaveTxt(0);
}

void controlWidget::bt_save2Txt_clicked()
{
    emit SendsaveTxt(1);
}

void controlWidget::bt_compare_clicked()
{
    ExternTool externtool;
    externtool.compareFileWithExternalTool(filePath.at(0),filePath.at(1));
    //emit sendCompare();
}

void controlWidget::bt_saveUlp_clicked()
{
    emit sendSaveOpareUlp();
}

void controlWidget::ptextEdit_input_TextChange()
{
    ptextEdit_output->clear();
    if(rbt_split1->isChecked())
    {
        split1_fun();
    }
    else if(rbt_split2->isChecked())
    {
        split2_fun();
    }
    else if(rbt_convert7C10->isChecked())
    {
        rbt_convert7C10_fun();
    }
}

void controlWidget::onRadioButtonClicked(int id)
{
    if(ptextEdit_input->toPlainText() != "")
    {
        ptextEdit_output->clear();
        switch (id)
        {
            case 4:
            split1_fun();
            break;

            case 5:
             split2_fun();
            break;

            case 6:
             rbt_convert7C10_fun();
            break;
        }
    }
}

void controlWidget::ptextEdit_ulp1_TextChange()
{
    disconnect(ptextEdit_ulp1,&QPlainTextEdit::textChanged,this,&controlWidget::ptextEdit_ulp1_TextChange);
    QString text = ptextEdit_ulp1->toPlainText();//去除多余空格
    ptextEdit_ulp1->clear();
    QStringList lines = text.split('\n');
    QStringList rowdat;
    for(int i = 0; i < lines.size(); i++)
    {
        if(lines.at(i).contains("=") && lines.at(i).contains("0x"))
        {
            QString tmp = lines.at(i).split("0x").back().toUpper().split(';').at(0);
            rowdat.append(tmp);
            if(rowdat.size() == 0x80)
                break;
        }
    }
    ptextEdit_ulp1->setPlainText(rowdat.join("\n"));
    if(!ptextEdit_ulp2->toPlainText().isEmpty())
    {
        compareStringLists();
    }
    connect(ptextEdit_ulp1,&QPlainTextEdit::textChanged,this,&controlWidget::ptextEdit_ulp1_TextChange);
}

void controlWidget::split1_fun()
{
    QString text = ptextEdit_input->toPlainText();
    QStringList lines = text.split('\n');
    bool noValue = false;
    for(int i = 0; i<lines.size(); i++)
    {
        QString line = lines.at(i).trimmed();
        if(line.contains("LEA"))
            continue;
        if(!line.isEmpty())
        {
            //补充MOV.w   R4, #0x19A  MOV.b   @R4, #1的情况
            QString tmp1 = line.split("#").back();
            if(!line.contains("@"))
            {
                noValue = true;
            }

            QString tmp = line.split("=").back().trimmed();
            QString tmp2 = tmp.split(";").at(0);
            if(tmp1.size() > tmp2.size())
            {
                ptextEdit_output->appendPlainText(tmp2 + " ");
            }
            else if(tmp1.size() < tmp2.size())
            {
                if(noValue == false)
                    ptextEdit_output->appendPlainText(tmp1 + " ");
                noValue = false;
            }
            else
            {
                ptextEdit_output->appendPlainText(tmp1 + "~");
            }
        }
    }
}

void controlWidget::split2_fun()
{
    QString text = ptextEdit_input->toPlainText().simplified();//去除多余空格
    int start = text.indexOf('{');
    int end = text.indexOf('}');
    if(start == -1 || end == -1 || end <= start)
    {
        return;
    }

    //提取{}中的内容
    QString content = text.mid(start + 1, end - start - 1);
    QStringList dataList;
    QString token;

    for(QChar c : content)
    {
        if(c.isSpace() || c == ',')
        {
            if(!token.isEmpty())
            {
                dataList.append(token);
                token.clear();
            }
        }
        else
        {
            token.append(c);
        }
    }
    if(!token.isEmpty())
    {
        dataList.append(token);
    }

    ptextEdit_output->setPlainText(dataList.join("\n"));
}

void controlWidget::clearFormatting()
{
    //清除编辑器格式
    QTextCharFormat clearForm1;
    clearForm1.setForeground(Qt::black);
    QTextCursor cursor1(ptextEdit_ulp1->document());
    cursor1.select(QTextCursor::Document);
    cursor1.setCharFormat(clearForm1);

    QTextCharFormat clearForm2;
    clearForm2.setForeground(Qt::black);
    QTextCursor cursor2(ptextEdit_ulp2->document());
    cursor2.select(QTextCursor::Document);
    cursor2.setCharFormat(clearForm1);
}

//void controlWidget::compareStringLists(const QStringList &list1, const QStringList &list2)
void controlWidget::compareStringLists()
{
    //获取两个文本编辑器内容
    QString text1 = ptextEdit_ulp1->toPlainText();
    QString text2 = ptextEdit_ulp2->toPlainText();

    //分割成行
    QStringList lines1 = text1.split('\n');
    QStringList lines2 = text2.split('\n');

    //清除之前的格式
    clearFormatting();

    //获取最大行数
    int maxLines = qMax(lines1.size(), lines2.size());

    //逐行比较
    for(int i = 0; i < maxLines; i++)
    {
        QString line1 = (i < lines1.size()) ? lines1[i] : "";
        QString line2 = (i < lines2.size()) ? lines2[i] : "";

        //创建格式
        QTextCharFormat redFormat;
        redFormat.setForeground(Qt::red);

        QTextCharFormat blackFormat;
        blackFormat.setForeground(Qt::black);

        //获取对应的光标
        QTextCursor cursor1(ptextEdit_ulp1->document()->findBlockByLineNumber(i));
        QTextCursor cursor2(ptextEdit_ulp2->document()->findBlockByLineNumber(i));

        if(line1 != line2)
        {
            //行不同，整行标红
            if(!line1.isEmpty())
            {
                cursor1.select(QTextCursor::LineUnderCursor);
                cursor1.setCharFormat(redFormat);
            }
            if(!line2.isEmpty())
            {
                cursor2.select(QTextCursor::LineUnderCursor);
                cursor2.setCharFormat(redFormat);
            }
        }
        else
        {
            //行内容相同，整行标黑
            if(!line1.isEmpty())
            {
                cursor1.select(QTextCursor::LineUnderCursor);
                cursor1.setCharFormat(blackFormat);
            }
            if(!line2.isEmpty())
            {
                cursor2.select(QTextCursor::LineUnderCursor);
                cursor2.setCharFormat(blackFormat);
            }
        }
    }
}

void controlWidget::rbt_convert7C10_fun()
{
    QString text = ptextEdit_input->toPlainText().simplified();//去除多余空格
    int start = text.indexOf('{');
    int end = text.indexOf('}');
    if(start == -1 || end == -1 || end <= start)
    {
        return;
    }

    //提取{}中的内容
    QString content = text.mid(start + 1, end - start - 1);
    QStringList dataList;
    QString token;

    for(QChar c : content)
    {
        if(c.isSpace() || c == ',')
        {
            if(!token.isEmpty())
            {
                dataList.append(token);
                token.clear();
            }
        }
        else
        {
            token.append(c);
        }
    }
    if(!token.isEmpty())
    {
        dataList.append(token);
    }

    QString ret;
    if(dataList.length() < 0x10)
    {
        return;
    }
    if("0xEF" == dataList.at(0))
    {
        ret.append("{");
        ret.append(dataList.at(0));//0
        ret.append(", ");
        ret.append(dataList.at(1));//1
        ret.append(", ");
        ret.append(dataList.at(2));//2
        ret.append(", ");
        ret.append(dataList.at(3));//3
        ret.append(", ");

        ret.append(dataList.at(4));//4
        ret.append(", ");
        ret.append(dataList.at(5));//5
        ret.append(", ");
        ret.append(dataList.at(6));//6
        ret.append(", ");
        ret.append(dataList.at(7));//7
        ret.append(", ");

        ret.append(dataList.at(8));//8
        ret.append(", ");
        ret.append(dataList.at(9));//9
        ret.append(", ");
        ret.append(dataList.at(0xA));//0xA
        ret.append(", ");
        ret.append(dataList.at(0xB));//0xB
        ret.append(", ");

        ret.append(dataList.at(0xC));//0xC
        ret.append(", ");
        ret.append(dataList.at(0xD));//0xD
        ret.append(", ");
        ret.append(dataList.at(0xE));//0xE
        ret.append(", ");
        ret.append(dataList.at(0xF));//0xF
        ret.append("}");
//        ret.append("{");
//        ret.append(dataList.at(2));//0
//        ret.append(", ");
//        ret.append(dataList.at(3));//1
//        ret.append(", ");
//        ret.append(dataList.at(0));//2
//        ret.append(", ");
//        ret.append(dataList.at(1));//3
//        ret.append(", ");

//        ret.append(dataList.at(6));//4
//        ret.append(", ");
//        ret.append(dataList.at(7));//5
//        ret.append(", ");
//        ret.append(dataList.at(4));//6
//        ret.append(", ");
//        ret.append(dataList.at(5));//7
//        ret.append(", ");

//        ret.append(dataList.at(0xB));//8
//        ret.append(", ");
//        ret.append(dataList.at(0xA));//9
//        ret.append(", ");
//        ret.append(dataList.at(9));//0xA
//        ret.append(", ");
//        ret.append(dataList.at(8));//0xB
//        ret.append(", ");

//        ret.append(dataList.at(0xE));//0xC
//        ret.append(", ");
//        ret.append(dataList.at(0xF));//0xD
//        ret.append(", ");
//        ret.append(dataList.at(0xC));//0xE
//        ret.append(", ");
//        ret.append(dataList.at(0xD));//0xF
//        ret.append("}");
    }
    else if("0xEF" == dataList.at(2))
    {
        ret.append("{");
        ret.append(dataList.at(2));//0
        ret.append(", ");
        ret.append(dataList.at(3));//1
        ret.append(", ");
        ret.append(dataList.at(0));//2
        ret.append(", ");
        ret.append(dataList.at(1));//3
        ret.append(", ");

        ret.append(dataList.at(6));//4
        ret.append(", ");
        ret.append(dataList.at(7));//5
        ret.append(", ");
        ret.append(dataList.at(4));//6
        ret.append(", ");
        ret.append(dataList.at(5));//7
        ret.append(", ");

        ret.append(dataList.at(0xB));//8
        ret.append(", ");
        ret.append(dataList.at(0xA));//9
        ret.append(", ");
        ret.append(dataList.at(9));//0xA
        ret.append(", ");
        ret.append(dataList.at(8));//0xB
        ret.append(", ");

        ret.append(dataList.at(0xE));//0xC
        ret.append(", ");
        ret.append(dataList.at(0xF));//0xD
        ret.append(", ");
        ret.append(dataList.at(0xC));//0xE
        ret.append(", ");
        ret.append(dataList.at(0xD));//0xF
        ret.append("}");
    }
    else if("0xEF" == dataList.at(3))
    {
        ret.append("{");
        ret.append(dataList.at(3));//0
        ret.append(", ");
        ret.append(dataList.at(2));//1
        ret.append(", ");
        ret.append(dataList.at(1));//2
        ret.append(", ");
        ret.append(dataList.at(0));//3
        ret.append(", ");

        ret.append(dataList.at(7));//4
        ret.append(", ");
        ret.append(dataList.at(6));//5
        ret.append(", ");
        ret.append(dataList.at(5));//6
        ret.append(", ");
        ret.append(dataList.at(4));//7
        ret.append(", ");

        ret.append(dataList.at(0xB));//8
        ret.append(", ");
        ret.append(dataList.at(0xA));//9
        ret.append(", ");
        ret.append(dataList.at(9));//0xA
        ret.append(", ");
        ret.append(dataList.at(8));//0xB
        ret.append(", ");

        ret.append(dataList.at(0xF));//0xC
        ret.append(", ");
        ret.append(dataList.at(0xE));//0xD
        ret.append(", ");
        ret.append(dataList.at(0xD));//0xE
        ret.append(", ");
        ret.append(dataList.at(0xC));//0xF
        ret.append("}");
    }
    else
    {
        ret.append("未知格式");
    }
    ptextEdit_output->setPlainText(ret);
}

void controlWidget::rbt_convertAarr_fun()
{

}

void controlWidget::showUlpData(const QStringList &dataList)
{
    ptextEdit_ulp2->clear();
    ptextEdit_ulp2->setPlainText(dataList.join("\n"));
    if(!ptextEdit_ulp1->toPlainText().isEmpty())
    {
        disconnect(ptextEdit_ulp1,&QPlainTextEdit::textChanged,this,&controlWidget::ptextEdit_ulp1_TextChange);
        compareStringLists();
        connect(ptextEdit_ulp1,&QPlainTextEdit::textChanged,this,&controlWidget::ptextEdit_ulp1_TextChange);
    }
}

void controlWidget::SplitrowUlpData(QStringList filePaths)
{
    QStringList rowDat;
    rowDat.clear();
    //检查文件是否存在
    QFile file(filePaths.at(0));
    if(!file.exists())
    {
        QMessageBox::warning(this,"文件不存在",
                             QString("文件不存在: %1").arg(filePaths.at(0)));
        return;
    }
    //打开文件
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this,"文件打开失败",
                             QString("无法打开文件: %1 \n 错误: %2")
                             .arg(filePaths.at(0)
                                  .arg(file.errorString())));
        return;
    }
    //将数据逐行读取到qstringlist
    QTextStream in(&file);
    QString content = in.readAll();
    rowDat = content.split('\n',Qt::SkipEmptyParts);

    file.close();
}

