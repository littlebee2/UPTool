#include "compared_asm.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QFutureWatcher>
#include <QtConcurrent/QtConcurrentRun>
ComPared_Asm::ComPared_Asm(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupSlots();
}

void ComPared_Asm::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0,0,0,0);

    //1.分区1(debug输出栏+数据库操作栏+数据库显示栏)
    QWidget *partOneWidget = new QWidget(this);
    partOneWidget->setObjectName("partOneWidget");

    //采用水平布局
    QVBoxLayout *partOneLayout = new QVBoxLayout();
    partOneLayout->setSpacing(0);
    partOneLayout->setContentsMargins(10,10,10,10);

    QVBoxLayout *ControlLayout = new QVBoxLayout();
    QHBoxLayout *Layout1 = new QHBoxLayout();
    btnChooseFile1 = new QPushButton();
    btnChooseFile1->setText("选择文件");
    Layout1->addWidget(btnChooseFile1,1);

    l_ChooseFile1Path = new QLineEdit();
    Layout1->addWidget(l_ChooseFile1Path,7);
    l_ChooseFile1Path->setReadOnly(true);

    l_startFile1 = new QLineEdit();
    Layout1->addWidget(l_startFile1,2);
    ControlLayout->addLayout(Layout1);

    QHBoxLayout *Layout2 = new QHBoxLayout();
    btnChooseFile2 = new QPushButton();
    btnChooseFile2->setText("选择文件");
    Layout2->addWidget(btnChooseFile2,3);

    l_ChooseFile2Path = new QLineEdit();
    Layout2->addWidget(l_ChooseFile2Path,7);
    l_ChooseFile2Path->setReadOnly(true);

    l_startFile2 = new QLineEdit();
    Layout2->addWidget(l_startFile2,2);
    ControlLayout->addLayout(Layout2);

    btnConvert = new QPushButton();
    btnConvert->setText("开始转换");
    ControlLayout->addWidget(btnConvert);
    partOneLayout->addLayout(ControlLayout,3);

    centralWidget = new QWidget();
    QVBoxLayout *centralLayout = new QVBoxLayout(centralWidget);//绑定布局
    centralLayout->setContentsMargins(0,0,0,0);

    partOneLayout->addWidget(centralWidget,7);
    mainLayout->addLayout(partOneLayout,3);

    //第二部分
    QHBoxLayout *partTwoLayout = new QHBoxLayout();
    pl_fun1 = new QPlainTextEdit();
    pl_fun1->setReadOnly(true);
    partTwoLayout->addWidget(pl_fun1,5);
    pl_fun2 = new QPlainTextEdit();
    pl_fun2->setReadOnly(true);
    partTwoLayout->addWidget(pl_fun2,5);

    mainLayout->addLayout(partTwoLayout,7);
}

void ComPared_Asm::setupSlots()
{
    setup_TreeView();
    connect(btnConvert,&QPushButton::clicked,this,&ComPared_Asm::btnConvert_clicked);
    connect(btnChooseFile1,&QPushButton::clicked,this,&ComPared_Asm::btnChooseFile1_clicked);
    connect(btnChooseFile2,&QPushButton::clicked,this,&ComPared_Asm::btnChooseFile2_clicked);
}

void ComPared_Asm::onFunctionClicked()
{

}

void ComPared_Asm::btnConvert_clicked()
{
    QString rootFun1,rootFun2;
    if(l_startFile1->text().isEmpty())
    {
        rootFun1 = "APP";
    }
    else
    {
        rootFun1 = l_startFile1->text();
    }

    if(l_startFile2->text().isEmpty())
    {
        rootFun2 = "APP";
    }
    else
    {
        rootFun2 = l_startFile2->text();
    }
//    QFuture<QString,QString> future;
//    //使用QtConcurrent 在后台线程执行取反
//    future= QtConcurrent::run(this,&MasterWidget::changeKeyProcess, currentRow);
//    //监听任务完成信号
//    QFutureWatcher<QByteArray> *watcher = new QFutureWatcher<QByteArray>(this);

//    connect(watcher,&QFutureWatcher<QByteArray>::finished,[=]()
//    {
//        QByteArray dat = future.result();
//        QMetaObject::invokeMethod(m_serialWorker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
//        watcher->deleteLater();
//    });
//    watcher->setFuture(future);
}

void ComPared_Asm::btnChooseFile1_clicked()
{
    l_ChooseFile1Path->clear();
    QString fileName;
    QString filter = "asm文件 (*.asm);";  // 设置文件过滤器，支持.asm文件
    fileName = QFileDialog::getOpenFileName(nullptr, "打开asm文件", "C:\\Users\\cg\\Desktop", filter);

    // 检查用户是否选择了文件
    if (!fileName.isEmpty())
    {
        // 用户选择了文件，返回文件路径
        l_ChooseFile1Path->setText(fileName);
    } else
    {
        // 用户取消了选择或关闭了对话框，返回空字符串
    }
}

void ComPared_Asm::btnChooseFile2_clicked()
{
    l_ChooseFile2Path->clear();
    QString fileName;
    QString filter = "asm文件 (*.asm);";  // 设置文件过滤器，支持.asm文件
    fileName = QFileDialog::getOpenFileName(nullptr, "打开asm文件", "C:\\Users\\cg\\Desktop", filter);

    // 检查用户是否选择了文件
    if (!fileName.isEmpty())
    {
        // 用户选择了文件，返回文件路径
        l_ChooseFile2Path->setText(fileName);
    } else
    {
        // 用户取消了选择或关闭了对话框，返回空字符串
    }
}

void ComPared_Asm::setup_TreeView()
{
    if(!centralWidget)
        return;
    //1.建立标准项模型
    QStandardItemModel *model = new QStandardItemModel(centralWidget);

    // 3. 创建树视图并绑定模型
    treeView = new QTreeView;
    treeView->setModel(model);
    treeView->setRootIsDecorated(true);   // 显示展开/折叠图标
    treeView->setHeaderHidden(true);      // 隐藏表头（纯树形展示更美观）
    treeView->setIndentation(20);
    treeView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    treeView->setExpandsOnDoubleClick(false);//仅运行单击点开

    //2.绑定点击信号
    connect(treeView,&QTreeView::clicked,this,&ComPared_Asm::onFunctionClicked);
    QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(centralWidget->layout());
    if(layout)
    {
        layout->addWidget(treeView);
    }

}
