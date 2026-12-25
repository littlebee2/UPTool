#include "updatawidget.h"
#include "QHBoxLayout"
#include "QVBoxLayout"
#include "QFileDialog"
#include "QDebug"
#include "QMessageBox"
#include <QTimer>
updatawidget::updatawidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupSlots();
//    QTimer *timer = new QTimer(this);
//    progress = 0;
//    connect(timer,&QTimer::timeout,this,[=](){
//        progress++;
//        ProgressBar->setValue(progress);
//        if(progress >= 100)
//            progress = 0;
//    });
//    timer->start(100);
}

updatawidget::~updatawidget()
{

}

void updatawidget::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    //分区1
    updateGroupBox = new QGroupBox();
    updateGroupBox->setTitle("升级区");
    QVBoxLayout *updateLayout = new QVBoxLayout(updateGroupBox);

 //文件选择分区
    QHBoxLayout *fileLayout = new QHBoxLayout();
    lb_updatePath = new QLabel(updateGroupBox);
    lb_updatePath->setText("升级文件路径");
    fileLayout->addWidget(lb_updatePath,1);
    lineEdit_updatePath = new QLineEdit(updateGroupBox);
    lineEdit_updatePath->setReadOnly(true);
    fileLayout->addWidget(lineEdit_updatePath,8);
    bt_OpenFile = new QPushButton(updateGroupBox);
    bt_OpenFile->setText("选择升级文件");
    fileLayout->addWidget(bt_OpenFile);
    updateLayout->addLayout(fileLayout);
//CRC保存区
    QHBoxLayout *crcLayout = new QHBoxLayout();
    lb_crc = new QLabel(updateGroupBox);
    lb_crc->setText("CRC:");
    crcLayout->addWidget(lb_crc,1);
    lineEdit_crc = new QLineEdit(updateGroupBox);
    lineEdit_crc->setReadOnly(true);
    crcLayout->addWidget(lineEdit_crc,8);
    bt_update = new QPushButton(updateGroupBox);
    bt_update->setText("一键升级");
    crcLayout->addWidget(bt_update);
    bt_stopUpdate = new QPushButton(updateGroupBox);
    bt_stopUpdate->setText("关闭升级");
    crcLayout->addWidget(bt_stopUpdate);
    updateLayout->addLayout(crcLayout,1);

//进度分区
    QHBoxLayout *progressLayout = new QHBoxLayout();
    lb_progress = new QLabel(updateGroupBox);
    lb_progress->setText("更新进度:");
    progressLayout->addWidget(lb_progress,1);
    ProgressBar = new QProgressBar(updateGroupBox);
//    ProgressBar->setRange(0,100);
    progressLayout->addWidget(ProgressBar,8);
    updateLayout->addLayout(progressLayout);
    mainLayout->addWidget(updateGroupBox,1);

    //分区2
    nknownGroupBox = new QGroupBox();
    //nknownGroupBox->setTitle("升级区");
    //QVBoxLayout *notuseLayout = new QVBoxLayout(nknownGroupBox);
//    nknownGroupBox->setTitle("升级区");
    mainLayout->addWidget(nknownGroupBox,1);
}

void updatawidget::setupSlots()
{
    connect(bt_OpenFile,&QPushButton::clicked,this,&updatawidget::on_bt_OpenFile_clicked);
    connect(bt_update,&QPushButton::clicked,this,&updatawidget::on_bt_update_clicked);
    connect(bt_stopUpdate,&QPushButton::clicked,this,&updatawidget::on_bt_stopUpdate_clicked);
}

void updatawidget::on_bt_OpenFile_clicked()
{
    uint16_t crc;
    QString patch = selectBinFile();
    qDebug()<<patch;
    if(patch != "")
    {
        lineEdit_updatePath->setText(patch);
        lineEdit_crc->clear();
        QFile file(patch);

        if (!file.open(QIODevice::ReadOnly))
        {
            qDebug() << "无法打开文件:" << patch;
            return; // 或处理错误
        }
        QByteArray dat = file.readAll(); // 读取整个文件到QByteArray中
        crc = calculateXOR(dat,(uint16_t)dat.length());
        QString crcText = QString("0x%1").arg(crc, 4, 16, QChar('0')).toUpper();
        lineEdit_crc->setText(crcText);
        file.close(); // 关闭文件（虽然QFile的析构函数也会关闭它
    }
}

uint8_t updatawidget::calculateXOR(QByteArray &dat, uint16_t len)
{
    uint8_t result = 0;
    for(uint16_t i = 0; i < len; i++)
    {
        result ^= static_cast<uint8_t>(dat.at(i));
    }
    return result;
}
void updatawidget::on_bt_update_clicked()
{
    int ret = QMessageBox::question(this, "升级", "确定要升级设备?",
                                    QMessageBox::Yes | QMessageBox::No);
    // 根据用户的选择来决定是否继续执行
    if (ret != QMessageBox::Yes)
    {
        return; // 如果用户选择 "否"，则退出程序
    }
    qDebug()<<"确定升级";

    if(!lineEdit_updatePath->text().isEmpty())
    {
        bt_update->setDisabled(true);
        emit AutoUpateSig(lineEdit_updatePath->text());
    }
}

void updatawidget::on_bt_stopUpdate_clicked()
{
    ProgressBar->setValue(0);
    bt_update->setDisabled(false);
}

void updatawidget::on_bt_ulpOpreate_clicked()
{

}


QString updatawidget::selectBinFile()
{
    QString fileName;
    QString filter = "Bin文件 (*.bin);;All Files (*)";  // 设置文件过滤器，支持.bin文件和所有文件
    fileName = QFileDialog::getOpenFileName(nullptr, "打开Bin文件", "D:\\chenrufu_manger\\SVN_K2\\crk_2\\TestTool\\cmt2300a_si3933_v1.6\\USER\\output", filter);

    // 检查用户是否选择了文件
    if (!fileName.isEmpty())
    {
        // 用户选择了文件，返回文件路径
        return fileName;
    } else
    {
        // 用户取消了选择或关闭了对话框，返回空字符串
        return QString();
    }
}

void updatawidget::UpdateMode_Exit()
{
    bt_update->setDisabled(false);
}

void updatawidget::ProgressBar_Update(int value)
{
    if(value == ProgressBar->maximum())
    {
        bt_update->setDisabled(false);
    }
    ProgressBar->setValue(value);
}

void updatawidget::ProgressBar_setRange(int maxValue)
{
    ProgressBar->setRange(0,maxValue);
}


