#include "comwidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "QtSerialPort/QSerialPortInfo"
#include <QMessageBox>
#include <QRegularExpression>
#include <QDebug>
#include <cmath>
comWidget::comWidget(SerialWorker *m_serialWoker, QWidget *parent) :
   QWidget(parent)
   ,serialworker(m_serialWoker)
{
    setupUI();
    populateSerialPorts();
    setupSlots();
}

comWidget::~comWidget()
{

}

void comWidget::on_btn_Swith_clicked()
{
    if(btn_Swith->text() == "打开串口")
    {
        QString portName = comComboBox->currentText();
        int baudRate = baudComboxBox->currentText().toUInt();
        QString checkStr = checkComboBox->currentText();
        int dataBit = dataComboxBox->currentText().toUInt();
        int stopBit = stopComboBox->currentText().toUInt();

        //使用QMetaObject::invokeMethod来确保在工作线程中启动串口
        QMetaObject::invokeMethod(serialworker,"startSerialPort",Qt::QueuedConnection,
                                  Q_ARG(QString,portName),Q_ARG(int,baudRate),Q_ARG(QString,checkStr),
                                  Q_ARG(int, dataBit), Q_ARG(int, stopBit));
    }
    else
    {
        QMetaObject::invokeMethod(serialworker,"stopSerialPort",Qt::QueuedConnection);
    }
}

void comWidget::handlerSerialState(bool flag)
{
    if(flag == true)
    {
        btn_Swith->setText("关闭串口");
        comComboBox->setDisabled(true);
        baudComboxBox->setDisabled(true);
        checkComboBox->setDisabled(true);
        dataComboxBox->setDisabled(true);
        stopComboBox->setDisabled(true);
        btn_flash->setDisabled(true);
        btn_send->setEnabled(true);
        btn_sendClear->setEnabled(true);
        btn_recvClear->setEnabled(true);
    }
    else
    {
        btn_Swith->setText("打开串口");
        comComboBox->setEnabled(true);
        baudComboxBox->setEnabled(true);
        checkComboBox->setEnabled(true);
        dataComboxBox->setEnabled(true);
        stopComboBox->setEnabled(true);
        btn_flash->setEnabled(true);
        btn_send->setDisabled(true);
        btn_sendClear->setDisabled(true);
        btn_recvClear->setDisabled(true);
    }
}

void comWidget::on_btn_flash_clicked()
{
    populateSerialPorts();
}

void comWidget::on_assciiCheckBox_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    bool tmp;
    if(assciiCheckBox->isChecked())
    {
        tmp = true;
        assciiFlag = true;
    }
    else
    {
        tmp = false;
        assciiFlag = false;
    }
    QMetaObject::invokeMethod(serialworker,"changeRecvMode",Qt::QueuedConnection,Q_ARG(bool,tmp));
    //emit sendOnlyShowDubug(arg1);
}

void comWidget::on_btn_recvClear_clicked()
{
    recvTextEdit->clear();
}

void comWidget::on_btn_cal_float_clicked()
{
    QString text = sendTextEdit->toPlainText();

    QStringList tokens = text.split(QRegularExpression("\\s+"),Qt::SkipEmptyParts);
    //3.三个字节一组解析
    if(tokens.size() % 3 != 0)
    {
        qDebug() << "数据不是3的倍数";
    }
    for(int i = 0; i+2 < tokens.size(); i+=3)
    {
        uint8_t buf[3];
        bool ok1,ok2,ok3;

        buf[0] = tokens[i].toUInt(&ok1,16);
        buf[1] = tokens[i+1].toUInt(&ok2,16);
        buf[2] = tokens[i+2].toUInt(&ok3,16);

        if(ok1 && ok2 && ok3)
        {
            float result = custom_buf_to_float24(buf);
            qDebug() << QString("解析组 [%1 %2 %3] -> %5").arg(tokens[i]).arg(tokens[i+1])
                                                         .arg(tokens[i+2]).arg(result);
            recvTextEdit->append(QString("解析组 [%1 %2 %3] -> %5").arg(tokens[i]).arg(tokens[i+1])
                    .arg(tokens[i+2]).arg(result));
        }
    }
}

//处理串口接收到的数据
void comWidget::handlerDataReceived(const QString &data)
{
    recvTextEdit->append(data);
}

void comWidget::handlerDataSend(const QString &data)
{
    sendTextEdit->append(data);
}

//处理串口接收错误的数据
void comWidget::handlerError(const QString &error)
{
    QMessageBox::critical(this,"错误",error);
}

void comWidget::noHFCheckBox_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    bool tmp;
    if(noHFCheckBox->isChecked())
    {
        tmp = true;
    }
    else
    {
        tmp = false;
    }
    QMetaObject::invokeMethod(serialworker,"changeHFshowMode",Qt::QueuedConnection,Q_ARG(bool,tmp));
}

void comWidget::noLFCheckBox_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    bool tmp;
    if(noLFCheckBox->isChecked())
    {
        tmp = true;
    }
    else
    {
        tmp = false;
    }
    QByteArray dat;
    dat.append(static_cast<uint8_t>(EVENT_CODE_LF));
    dat.append(static_cast<uint8_t>(CMD_LF_OPENORCLOSE));
    dat.append(static_cast<uint8_t>(tmp));//0时打开接收函数，1时关闭接收函数
    QMetaObject::invokeMethod(serialworker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
    QMetaObject::invokeMethod(serialworker,"changeLFshowMode",Qt::QueuedConnection,Q_ARG(bool,tmp));
}

void comWidget::assciiCheckBox_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    bool tmp;
    if(assciiCheckBox->isChecked())
    {
        tmp = true;
    }
    else
    {
        tmp = false;
    }
    QMetaObject::invokeMethod(serialworker,"changeRecvMode",Qt::QueuedConnection,Q_ARG(bool,tmp));
}

void comWidget::setupUI()
{
    this->setStyleSheet("background-color:rgb(220,240,255);");
//整体使用水平布局
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(10, 0, 0, 10);
//1.控制区
    controlGroupBox = new QGroupBox(this);
    controlGroupBox->setTitle("串口配置");

    QVBoxLayout *conGBLayout = new QVBoxLayout(controlGroupBox);
    comComboBox = new QComboBox(controlGroupBox);
    baudComboxBox = new QComboBox(controlGroupBox);
    baudComboxBox->addItems({"1500000","115200", "9600", "38400", "19200", "57600","921600","2000000"});
    checkComboBox = new QComboBox(controlGroupBox);
    checkComboBox->addItems({"None", "Odd", "Even", "Mark", "Space"});
    dataComboxBox = new QComboBox(controlGroupBox);
    dataComboxBox->addItems({"8", "7", "6", "5"});
    stopComboBox = new QComboBox(controlGroupBox);
    stopComboBox->addItems({"1", "1.5", "2"});
    floatComboxBox = new QComboBox(controlGroupBox);
    conGBLayout->addWidget(comComboBox);
    conGBLayout->addWidget(baudComboxBox);
    conGBLayout->addWidget(checkComboBox);
    conGBLayout->addWidget(dataComboxBox);
    conGBLayout->addWidget(stopComboBox);
    conGBLayout->addWidget(floatComboxBox);

    QHBoxLayout *hlayout = new QHBoxLayout();
    btn_Swith = new QPushButton();
    btn_Swith->setText("打开串口");
    btn_flash = new QPushButton();
    btn_flash->setText("刷新");
    hlayout->addWidget(btn_Swith);
    hlayout->addWidget(btn_flash);

    conGBLayout->addLayout(hlayout);

    mainLayout->addWidget(controlGroupBox);

//2.发送区
    sendGroupBox = new QGroupBox(this);
    sendGroupBox->setTitle("发送区");

    QVBoxLayout *sendGBLayout = new QVBoxLayout(sendGroupBox);

    sendShowTextEdit = new QTextEdit();
    sendGBLayout->addWidget(sendShowTextEdit);
    sendTextEdit = new QTextEdit();
    sendGBLayout->addWidget(sendTextEdit);

    QHBoxLayout *hlayout2 = new QHBoxLayout();

    btn_cal_float = new QPushButton();
    btn_cal_float->setText("计算Float");

    btn_send = new QPushButton();
    btn_send->setText("发送");

    btn_sendClear = new QPushButton();
    btn_sendClear->setText("清空");

    QSpacerItem *space = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
    hlayout2->addSpacerItem(space);
    hlayout2->addWidget(btn_cal_float);
    hlayout2->addWidget(btn_send);
    hlayout2->addWidget(btn_sendClear);

    sendGBLayout->addLayout(hlayout2);

    mainLayout->addWidget(sendGroupBox);

//接收区
    recvGroupBox = new QGroupBox(this);
    recvGroupBox->setTitle("接收区");

    QVBoxLayout *reecvGBLayout = new QVBoxLayout(recvGroupBox);

    recvTextEdit = new QTextEdit();
    recvTextEdit->setTextColor("#000000");
    reecvGBLayout->addWidget(recvTextEdit);

    QHBoxLayout *hlayout3 = new QHBoxLayout();
    QSpacerItem *space2 = new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Fixed);
    hlayout3->addSpacerItem(space2);

    noHFCheckBox = new QCheckBox();
    noHFCheckBox->setText("不显示高频数据");
    noHFCheckBox->setChecked(false);
    hlayout3->addWidget(noHFCheckBox);

    noLFCheckBox = new QCheckBox();
    noLFCheckBox->setText("不显示低频数据");
    noLFCheckBox->setChecked(false);
    hlayout3->addWidget(noLFCheckBox);

    assciiCheckBox = new QCheckBox();
    assciiCheckBox->setText("仅仅接收ASSCII码");
    assciiCheckBox->setChecked(false);
    hlayout3->addWidget(assciiCheckBox);

    btn_recvClear = new QPushButton();
    btn_recvClear->setText("清空");

    hlayout3->addWidget(btn_recvClear);
    reecvGBLayout->addLayout(hlayout3);

    mainLayout->addWidget(recvGroupBox);

    btn_send->setDisabled(true);
    btn_sendClear->setDisabled(true);
    btn_recvClear->setDisabled(true);
}

void comWidget::populateSerialPorts()
{
    comComboBox->clear();
    const QList<QSerialPortInfo> serialPorts = QSerialPortInfo::availablePorts();
    for(const QSerialPortInfo &info : serialPorts)
    {
        comComboBox->addItem(info.portName());
    }
}

void comWidget::setupSlots()
{
    connect(btn_Swith,&QPushButton::clicked,this,&comWidget::on_btn_Swith_clicked);
    connect(btn_flash,&QPushButton::clicked,this,&comWidget::on_btn_flash_clicked);

    connect(btn_cal_float,&QPushButton::clicked,this,&comWidget::on_btn_cal_float_clicked);
    connect(btn_recvClear,&QPushButton::clicked,this,&comWidget::on_btn_recvClear_clicked);

    connect(serialworker,&SerialWorker::serialStatu,this,&comWidget::handlerSerialState);
    connect(serialworker,&SerialWorker::dataReceived,this,&comWidget::handlerDataReceived);
    connect(serialworker,&SerialWorker::writeData,this,&comWidget::handlerDataSend);
    connect(serialworker,&SerialWorker::errorOccurred,this,&comWidget::handlerError);
    //connect(serialWorker,&SerialWorker::debugPrintf,this,&comWidget::handlerDebugRecived);

    connect(noLFCheckBox,&QCheckBox::stateChanged,this,&comWidget::noLFCheckBox_stateChanged);
    connect(noHFCheckBox,&QCheckBox::stateChanged,this,&comWidget::noHFCheckBox_stateChanged);
    connect(assciiCheckBox,&QCheckBox::stateChanged,this,&comWidget::on_assciiCheckBox_stateChanged);


}

bool comWidget::getAssciiFlag()
{
    return assciiFlag;
}

float comWidget::custom_buf_to_float24(uint8_t buf[])
{
//    int exponen_byte = (int8_t)buf[2];
//    return powf(2.0f,(float)(exponen_byte - 1));
    if(buf[2] == 0x80 && static_cast<uint16_t>(buf[1] << 8 | buf[0]) == 0)
    {
        return 0.00;
    }
//    if(buf[2] == 0x7F && static_cast<uint16_t>(buf[1] << 8 | buf[0]) == 0X7FFF)
//    {
//        return 0.00;
//    }
//    if(buf[2] == 0x7F && static_cast<uint16_t>(buf[1] << 8 | buf[0]) == 0XFFFF)
//    {
//        return 0.00;
//    }
    char exp = static_cast<char>(buf[2]);
    uint16_t frc = static_cast<uint16_t>(buf[1] << 8 | buf[0]);
    float temp;
        temp = powf(2.0,(float)(exp-16));
        temp *= (float)(frc|0x8000);
        if(frc & 0x8000)
            temp *= -1;
        return temp;
}
