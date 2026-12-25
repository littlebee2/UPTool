#include "mrk3link.h"
#include <QDebug>
#include <QTimer>
#include <QDir>
MRK3Link::MRK3Link(QWidget *parent) : QWidget(parent)
{
    process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
    setupUI();
    setupSlots();
}

MRK3Link::~MRK3Link()
{
    if(process != Q_NULLPTR)
    {
        process->close();
        delete process;
        process = Q_NULLPTR;
    }
}

void MRK3Link::setupUI()
{
    QHBoxLayout *mianLayout = new QHBoxLayout(this);

    QVBoxLayout *OnePartLayout = new QVBoxLayout(this);
    // 2. 输出显示区 (QPlainTextEdit)
    outputEdit = new QPlainTextEdit(this);
    outputEdit->setReadOnly(true); // 只读
    outputEdit->setPlaceholderText("程序输出将显示在这里...");
    OnePartLayout->addWidget(outputEdit,19);

    QHBoxLayout *TwoPartLayout = new QHBoxLayout(this);
    LineEidt_Msg = new QLineEdit(this);
    TwoPartLayout->addWidget(LineEidt_Msg,19);
    bnt_send = new QPushButton(this);
    bnt_send->setText("发送");
    TwoPartLayout->addWidget(bnt_send,1);
    OnePartLayout->addLayout(TwoPartLayout,1);
    mianLayout->addLayout(OnePartLayout,19);


    QVBoxLayout *controlLayout = new QVBoxLayout(this);
    bnt_reset = new QPushButton(this);
    bnt_reset->setText("复位");
    controlLayout->addWidget(bnt_reset);

    bnt_erase = new QPushButton(this);
    bnt_erase->setText("擦除");
    controlLayout->addWidget(bnt_erase);

    bnt_rulp = new QPushButton(this);
    bnt_rulp->setText("读ULP");
    controlLayout->addWidget(bnt_rulp);

    bnt_download_TestErom = new QPushButton(this);
    bnt_download_TestErom->setText("下载拼包EROM");
    controlLayout->addWidget(bnt_download_TestErom);

    bnt_download_TestUlp = new QPushButton(this);
    bnt_download_TestUlp->setText("下载拼包ULP");
    controlLayout->addWidget(bnt_download_TestUlp);

    bnt_clear = new QPushButton(this);
    bnt_clear->setText("清空");
    controlLayout->addWidget(bnt_clear);
    mianLayout->addLayout(controlLayout,1);


}

void MRK3Link::setupSlots()
{
    // 1. 进程输出信号
    connect(process, &QProcess::readyRead, this, &MRK3Link::read_data);
//    connect(process, &QProcess::readyReadStandardOutput, this, &MRK3Link::onReadyReadStandardOutput);
    connect(process, &QProcess::readyReadStandardError, this, &MRK3Link::onReadyReadStandardError);
    //2.复位按键
    connect(bnt_reset, &QPushButton::clicked, this, &MRK3Link::on_btn_reset_clicked);
    connect(bnt_download_TestErom, &QPushButton::clicked, this, &MRK3Link::on_bnt_download_TestErom_clicked);
    connect(bnt_download_TestUlp, &QPushButton::clicked, this, &MRK3Link::on_bnt_download_TestUlp_clicked);
    connect(bnt_rulp, &QPushButton::clicked, this, &MRK3Link::on_bnt_rulp_clicked);
    connect(bnt_clear, &QPushButton::clicked, this, &MRK3Link::on_bnt_clear_clicked);
    connect(bnt_send, &QPushButton::clicked, this, &MRK3Link::on_bnt_send_clicked);
    connect(bnt_erase, &QPushButton::clicked, this, &MRK3Link::on_bnt_erase_clicked);
//    // 2. 进程生命周期信号
//    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
//                this, &MRK3Link::onProcessFinished);
//    connect(process, &QProcess::errorOccurred, this, &MRK3Link::onProcessError);
}

void MRK3Link::onReadyReadStandardOutput()
{
    // 读取标准输出
    QByteArray data = process->readAllStandardOutput();
    // 将 QByteArray 转换为 QString 并追加到文本框
    // 使用 fromLocal8Bit 兼容 Windows 控制台常见的 GBK 编码，如果是 UTF8 则用 fromUtf8
    QString text = QString::fromLocal8Bit(data);
    outputEdit->appendPlainText(text);

    // 自动滚动到底部
    //    outputEdit->verticalScrollBar();
}

void MRK3Link::read_data()
{
    QByteArray bytes = process->readAll();
    QString msg = QString::fromLocal8Bit(bytes);
    outputEdit->appendPlainText(msg);
    outputEdit->update();

//    qDebug() << msg << endl;
}

void MRK3Link::on_btn_reset_clicked()
{
    Send_MRK3Link("h");
}

void MRK3Link::on_bnt_download_TestErom_clicked()
{
    Send_MRK3Link("download erom, C:\\Users\\cg\\Desktop\\Test_N29A1\\output_29A1_EROM.hex");
}

void MRK3Link::on_bnt_download_TestUlp_clicked()
{
    Send_MRK3Link("download ulp, C:\\Users\\cg\\Desktop\\Test_N29A1\\29A1_ULP.hex");
}

void MRK3Link::on_bnt_rulp_clicked()
{
    outputEdit->clear();
    Send_MRK3Link("rulp 0 200");
}

void MRK3Link::on_bnt_clear_clicked()
{
    outputEdit->clear();
}

void MRK3Link::on_bnt_send_clicked()
{
    QString msg =  LineEidt_Msg->text();
    if(msg.isEmpty() != true)
    {
        Send_MRK3Link(msg);
    }
}

void MRK3Link::on_bnt_erase_clicked()
{
    Send_MRK3Link("erase");
}

void MRK3Link::onReadyReadStandardError()
{
    QByteArray data = process->readAllStandardError();
    QString text = QString::fromLocal8Bit(data);
    outputEdit->appendPlainText("[ERR] " + text);
}

void MRK3Link::onSendCommand()
{

}

void MRK3Link::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{

}

void MRK3Link::onProcessError(QProcess::ProcessError error)
{

}

void MRK3Link::Send_MRK3Link(QString cmd)
{
    //"C:\\Windows\\System32\\WindowsPowerShell\\v1.0\\powershell.exe";
    // 1. 定义工作目录
    QString dir = "E:\\Synopsys\\ipp-mrk3-e\\M-2017.03\\win64\\bin\\WINbin";

    // 2. 拼接完整路径 (使用 QDir 处理路径最安全)
    QString program = QDir(dir).absoluteFilePath("MRK3Link.exe");

    // 3. 设置工作目录 (这对于程序内部加载 DLL 很重要)
    process->setWorkingDirectory(dir);

    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    // 手动添加 Synopsys 需要的路径，例如：
    env.insert("PATH", "E:/Synopsys/ipp-mrk3-e/M-2017.03/win64/bin/" + env.value("PATH"));
    process->setProcessEnvironment(env);

    QStringList parms;
    parms.append("--");
    parms.append(cmd);
    process->start(program,parms,QIODevice::ReadWrite);

    if (!process->waitForStarted(100))
    {
        qDebug() << "启动失败，错误信息：" << process->errorString();
        outputEdit->appendPlainText("错误: 无法启动 MRK3Link.exe");
    } else
    {
    }
}
