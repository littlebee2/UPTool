#include "si3933widget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QDebug>
#include "Variable.h"
Si3933widget::Si3933widget(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupSlots();

}

void Si3933widget::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    //分区1
    controlGroupBox = new QGroupBox(this);
    controlGroupBox->setTitle("控制区");
    QVBoxLayout *conLayout = new QVBoxLayout(controlGroupBox);

    QHBoxLayout *registerLayout = new QHBoxLayout();

    lb_register = new QLabel(controlGroupBox);
    lb_register->setText("寄存器:");
    registerLayout->addWidget(lb_register);

    cbb_register = new QComboBox(controlGroupBox);
    cbb_register->addItem("all");
    for(int i = 0; i < 22; i++)
    {
        cbb_register->addItem(QString("Register %1").arg(i));
    }
    registerLayout->addWidget(cbb_register);
    conLayout->addLayout(registerLayout);

    QHBoxLayout *valueLayout = new QHBoxLayout();

    lb_value = new QLabel();
    lb_value->setText("数值:");
    valueLayout->addWidget(lb_value);

    ledit_value = new QLineEdit();
    valueLayout->addWidget(ledit_value);
    conLayout->addLayout(valueLayout);

    bt_setup = new QPushButton(controlGroupBox);
    bt_setup->setText("配置");
    conLayout->addWidget(bt_setup);

    bt_resetRSSI = new QPushButton(controlGroupBox);
    bt_resetRSSI->setText("复位RSSI");
    conLayout->addWidget(bt_resetRSSI);

    bt_clearAwakeup = new QPushButton(controlGroupBox);
    bt_clearAwakeup->setText("清除芯片的唤醒状态");
    conLayout->addWidget(bt_clearAwakeup);

    bt_resetRegister = new QPushButton(controlGroupBox);
    bt_resetRegister->setText("寄存器默认值");
    conLayout->addWidget(bt_resetRegister);

    bt_readRegister = new QPushButton(controlGroupBox);
    bt_readRegister->setText("读取寄存器");
    conLayout->addWidget(bt_readRegister);

    bt_writeRegister = new QPushButton(controlGroupBox);
    bt_writeRegister->setText("写入缓冲寄存器");
    conLayout->addWidget(bt_writeRegister);

    bt_readRSSI = new QPushButton(controlGroupBox);
    bt_readRSSI->setText("读取RSSI");
    conLayout->addWidget(bt_readRSSI);

    bt_Mode  = new QPushButton(controlGroupBox);
    bt_Mode->setText("使用新配置");
    conLayout->addWidget(bt_Mode);

    mainLayout->addWidget(controlGroupBox,1);


    //分区2
    setupGroupBox = new QGroupBox(this);
    setupGroupBox->setTitle("配置电容和频率");
    mainLayout->addWidget(setupGroupBox,1);
    //分区1
    nkown1GroupBox = new QGroupBox(this);
    nkown1GroupBox->setTitle("没实现");
    mainLayout->addWidget(nkown1GroupBox,1);
    //分区1
    nkown2GroupBox = new QGroupBox(this);
    nkown2GroupBox->setTitle("没实现");
    mainLayout->addWidget(nkown2GroupBox,1);
}

void Si3933widget::setupSlots()
{
    //分区1
    connect(bt_setup,&QPushButton::clicked,this,&Si3933widget::bt_setup_clicked);
    connect(bt_resetRSSI,&QPushButton::clicked,this,&Si3933widget::bt_resetRSSI_clicked);
    connect(bt_clearAwakeup,&QPushButton::clicked,this,&Si3933widget::bt_clearAwakeup_clicked);
    connect(bt_resetRegister,&QPushButton::clicked,this,&Si3933widget::bt_resetRegister_clicked);
    connect(bt_readRegister,&QPushButton::clicked,this,&Si3933widget::bt_readRegister_clicked);
    connect(bt_writeRegister,&QPushButton::clicked,this,&Si3933widget::bt_writeRegister_clicked);
    connect(bt_readRSSI,&QPushButton::clicked,this,&Si3933widget::bt_readRSSI_clicked);
    connect(bt_Mode,&QPushButton::clicked,this,&Si3933widget::bt_Mode_clicked);
}

void Si3933widget::bt_setup_clicked()
{
    QString strvalue =  ledit_value->text().trimmed();//获取输入并去除空格
    QString strAddr = cbb_register->currentText().split(" ").last();
    bool okaddr,okvalue;

    int addr = strAddr.toInt(&okaddr,10);

    int value = strvalue.toInt(&okvalue,16);
    if(okaddr && okvalue)
    {
         qDebug() << QString("register %1:%2").arg(QString::number(addr,10)).arg(QString::number(value,16));
         sendSi3933Msg(static_cast<uint8_t>(addr),static_cast<uint8_t>(value));
    }
}

void Si3933widget::bt_resetRSSI_clicked()
{
    sendSi3933Command(COMMAND_RESETRSSI);
}

void Si3933widget::bt_clearAwakeup_clicked()
{
    sendSi3933Command(COMMAND_CLEARWAKEUP);
}

void Si3933widget::bt_resetRegister_clicked()
{
    sendSi3933Command(COMMAND_DEFAULT);
}

void Si3933widget::bt_readRegister_clicked()
{
    QString strAddr = cbb_register->currentText();
    if(strAddr == "all")
    {
        for(int i = 0; i < 22; i++)
        {
            sendSi3933ReadRegister(i);
        }
    }
    else
    {
        bool okaddr;
        QString Addr = cbb_register->currentText().split(" ").last();
        int addr = Addr.toInt(&okaddr,10);
        sendSi3933ReadRegister(addr);
    }
}

void Si3933widget::bt_writeRegister_clicked()
{
    QString strAddr = cbb_register->currentText();
    if(strAddr == "all")
    {
        for(int i = 0; i < 22; i++)
        {
            sendSi3933Msg(i,registerBuff[i]);
            qDebug() << "register " << i << ": " << registerBuff[i];
        }
    }
    else
    {
        bool okaddr;
        QString Addr = cbb_register->currentText().split(" ").last();
        int addr = Addr.toInt(&okaddr,10);
        sendSi3933Msg(static_cast<uint8_t>(addr),static_cast<uint8_t>(registerBuff[addr]));
        qDebug() << "register " << addr << ": " << registerBuff[addr];
    }
}

void Si3933widget::bt_readRSSI_clicked()
{
    sendSi3933ReadRegister(0xa);
    sendSi3933ReadRegister(0xb);
    sendSi3933ReadRegister(0xc);
}

void Si3933widget::bt_Mode_clicked()
{
    if(bt_Mode->text() == "使用新配置")
    {
        sendSi3933Command(COMMAND_NEWMODE);
        bt_Mode->setText("使用旧配置");
    }
    else if(bt_Mode->text() == "使用旧配置")
    {
        sendSi3933Command(COMMAND_OLDMODE);
        bt_Mode->setText("使用新配置");
    }
}
