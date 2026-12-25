#include "searchkuwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QFileDialog>
searchKuwidget::searchKuwidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupValue();
    setupSlots();
}

void searchKuwidget::setupUI()
{
    //QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0,0,0,0);

    //分区1，搜索栏+加入文件夹
    QWidget *partOneWidget = new QWidget(this);
    partOneWidget->setObjectName("partOneWidget");

    QVBoxLayout *partOneLayout = new QVBoxLayout(partOneWidget);
    partOneLayout->setSpacing(0);
    partOneLayout->setContentsMargins(0,1,0,0);
    //
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchEdit = new QLineEdit(partOneWidget);
    // 设置字体：微软雅黑，10pt（对应中文 5 号字），加粗
    QFont font("Microsoft YaHei", 10); // 10pt ≈ 中文 5号字
    font.setBold(true);
    searchEdit->setFont(font);

    // 设置样式表：黑底白字
    searchEdit->setStyleSheet(
        "QLineEdit {"
            "background-color: white;"   // 黑色背景
            "color: black;"              // 白色文字
            "selection-background-color: darkBlue;"  // 可选：选中时的背景色
            "selection-color: yellow;"   // 可选：选中时的文字颜色
        "}"
    );
    searchLayout->addWidget(searchEdit);
    btnCodeBrowse = new QPushButton(partOneWidget);
    btnCodeBrowse->setText("预览");
    searchLayout->addWidget(btnCodeBrowse,1);
    searchLayout->addStretch(7);


    model = new QStringListModel(this);
    listView = new QListView(this);

    partOneLayout->addLayout(searchLayout,2);
    partOneLayout->addWidget(listView,8);

    //分区2是一个stackwidget
    stackedWidget = new QStackedWidget();
    stackedWidget->setContentsMargins(10,1,10,10);
    //页面1
    codeEditor = new QTextEdit();
    codeEditor->setReadOnly(true);
    stackedWidget->addWidget(codeEditor);

    //页面2
    imageLable = new QLabel();
    stackedWidget->addWidget(imageLable);

    mainLayout->addWidget(stackedWidget,7);
    mainLayout->addWidget(partOneWidget,3);
}

void searchKuwidget::setupSlots()
{
    connect(btnCodeBrowse,&QPushButton::clicked,this,[=]()
        {
            QString fileName = QFileDialog::getOpenFileName(this,"打开文件",QDir::currentPath(),"CODE FILE(*.c *.cpp *.h)");
            if(fileName != nullptr)
            {
                loadFile(codeEditor,fileName);
            }
        }
    );

    connect(searchEdit,&QLineEdit::textChanged,this,&searchKuwidget::searchEdit_OnTextChange);
    connect(listView,&QListView::clicked,this,&searchKuwidget::listView_onItemClicked);
}

void searchKuwidget::setupValue()
{
    QDir dir(":/ku/ku/PNG");
    QStringList pngFiles = dir.entryList(QStringList() << "*.png",QDir::Files, QDir::Name);

    QDir filedir(":/fun/ku/fun");
    QStringList cFiles = filedir.entryList(QStringList() << "*.c",QDir::Files, QDir::Name);

    allNames = pngFiles + cFiles;
    //设置模型以及视图
    model->setStringList(allNames);
    listView->setModel(model);
}


void searchKuwidget::loadFile(QTextEdit *textEdit, QString fileName)
{
    //Qfile默认使用支持格式是UTF-8
    QFile file(fileName);
    file.open(QIODevice::ReadOnly);

    QByteArray array = file.readAll();
    file.close();

    textEdit->setPlainText(QString(array));

    codeHighlighter = new CodeHighlighter(codeEditor->document());
//        //delete codeHighlighter;
}

void searchKuwidget::searchEdit_OnTextChange(const QString &text)
{
    QStringList fileterList;
    for(const QString &name : allNames)
    {
        if(name.contains(text,Qt::CaseInsensitive))//模糊搜索
        {
            fileterList << name;
        }
    }
    model->setStringList(fileterList);
}

void searchKuwidget::listView_onItemClicked(const QModelIndex &index)
{
    QString selectName = index.data(Qt::DisplayRole).toString();
    if(selectName.contains(".png"))
    {
        QString imagePath = QString(":/ku/ku/PNG/%1").arg(selectName);
        QPixmap pixmap(imagePath);
        if(!pixmap.isNull())
        {
            imageLable->setPixmap(pixmap);
        }
        else
        {
            imageLable->setText("无法加载图片" + selectName);
        }
        stackedWidget->setCurrentWidget(imageLable);
    }
    else if(selectName.contains(".c"))
    {
        QString cFilePath = QString(":/fun/ku/fun/%1").arg(selectName);

        if(!cFilePath.isNull())
        {
            loadFile(codeEditor,cFilePath);
        }
        else
        {
            codeEditor->setText("无法读出文件");
        }
        stackedWidget->setCurrentWidget(codeEditor);
    }
}
