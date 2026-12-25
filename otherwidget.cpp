#include "otherwidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QtMath>
#include <QMessageBox>
#include <QTimer>
#include "fileoperation.h"
#include <QDebug>
#include <QFutureWatcher>
#include <QtConcurrent/QtConcurrentRun>

otherwidget::otherwidget(SerialWorker *serialWorker, QWidget *parent) : QWidget(parent)
  ,m_serialWorker(serialWorker)
{
    setupUI();
    setupSlots();
}

void otherwidget::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

//分区1
    addKeyGroupBox = new QGroupBox(this);
    addKeyGroupBox->setTitle("识别参数");
 //1.1采用垂直分布
    QVBoxLayout *Layout = new QVBoxLayout(addKeyGroupBox);

    QHBoxLayout *layout_1 = new QHBoxLayout();
    //1.1.1 采用垂直分布
    QVBoxLayout *layout_1_1 = new QVBoxLayout();

    QHBoxLayout *layout_1_1_1 = new QHBoxLayout();
    lb_keyname = new QLabel(addKeyGroupBox);
    lb_keyname->setText("工程号: ");
    layout_1_1_1->addWidget(lb_keyname);
    ledit_keyname = new QLineEdit(addKeyGroupBox);
    layout_1_1_1->addWidget(ledit_keyname);
    layout_1_1->addLayout(layout_1_1_1);

    QHBoxLayout *layout_1_1_2 = new QHBoxLayout();
    lb_register0 = new QLabel(addKeyGroupBox);
    lb_register0->setText("寄存器0:");
    layout_1_1_2->addWidget(lb_register0);
    ledit_register0 = new QLineEdit(addKeyGroupBox);
    layout_1_1_2->addWidget(ledit_register0);
    layout_1_1->addLayout(layout_1_1_2);

    QHBoxLayout *layout_1_1_3 = new QHBoxLayout();
    lb_register1 = new QLabel(addKeyGroupBox);
    lb_register1->setText("寄存器1:");
    layout_1_1_3->addWidget(lb_register1);
    ledit_register1 = new QLineEdit(addKeyGroupBox);
    layout_1_1_3->addWidget(ledit_register1);
    layout_1_1->addLayout(layout_1_1_3);

    QHBoxLayout *layout_1_1_4 = new QHBoxLayout();
    lb_register2 = new QLabel(addKeyGroupBox);
    lb_register2->setText("寄存器2:");
    layout_1_1_4->addWidget(lb_register2);
    ledit_register2 = new QLineEdit(addKeyGroupBox);
    layout_1_1_4->addWidget(ledit_register2);
    layout_1_1->addLayout(layout_1_1_4);

    QHBoxLayout *layout_1_1_5 = new QHBoxLayout();
    lb_register3 = new QLabel(addKeyGroupBox);
    lb_register3->setText("寄存器3:");
    layout_1_1_5->addWidget(lb_register3);
    ledit_register3 = new QLineEdit(addKeyGroupBox);
    layout_1_1_5->addWidget(ledit_register3);
    layout_1_1->addLayout(layout_1_1_5);

    layout_1->addLayout(layout_1_1);

    pEdit_output = new QPlainTextEdit(addKeyGroupBox);
    pEdit_output->setReadOnly(true);
    layout_1->addWidget(pEdit_output);

    Layout->addLayout(layout_1,8);

    QHBoxLayout *layout_2 = new QHBoxLayout(addKeyGroupBox);
    bt_addKey = new QPushButton(addKeyGroupBox);
    bt_addKey->setText("添加钥匙");
    layout_2->addWidget(bt_addKey);

    bt_addPke = new QPushButton(addKeyGroupBox);
    bt_addPke->setText("添加PKE");
    layout_2->addWidget(bt_addPke);

    bt_convert = new QPushButton(addKeyGroupBox);
    bt_convert->setText("转换");
    layout_2->addWidget(bt_convert);

    Layout->addLayout(layout_2,2);

    mainLayout->addWidget(addKeyGroupBox,1);
//测试
    testGroupBox = new QGroupBox(this);
    testGroupBox->setTitle("测试");
    QVBoxLayout *testLayout = new QVBoxLayout(testGroupBox);


    QHBoxLayout *testlayout_1 = new QHBoxLayout();
    lb_path1 = new QLabel(testGroupBox);
    lb_path1->setText("频率1路径: ");
    testlayout_1->addWidget(lb_path1);
    ledit_path1 = new QLineEdit(testGroupBox);
    testlayout_1->addWidget(ledit_path1);
    testLayout->addLayout(testlayout_1);

    QHBoxLayout *testlayout_2 = new QHBoxLayout();
    lb_path2 = new QLabel(testGroupBox);
    lb_path2->setText("频率2路径:");
    testlayout_2->addWidget(lb_path2);
    ledit_path2 = new QLineEdit(testGroupBox);
    testlayout_2->addWidget(ledit_path2);
    testLayout->addLayout(testlayout_2);

    QHBoxLayout *testlayout_3 = new QHBoxLayout();
    lb_ContinuesameFre = new QLabel(testGroupBox);
    lb_ContinuesameFre->setText("相同频率连续帧数:");
    testlayout_3->addWidget(lb_ContinuesameFre);
    ledit_ContinuesameFre = new QLineEdit(testGroupBox);
    testlayout_3->addWidget(ledit_ContinuesameFre);
    testLayout->addLayout(testlayout_3);

    QHBoxLayout *layout_4 = new QHBoxLayout();
    lb_interValTime = new QLabel(testGroupBox);
    lb_interValTime->setText("每帧的时间:");
    layout_4->addWidget(lb_interValTime);
    ledit_interValTime = new QLineEdit(testGroupBox);
    layout_4->addWidget(ledit_interValTime);
    testLayout->addLayout(layout_4);

    bt_testFre = new QPushButton(testGroupBox);
    bt_testFre->setText("测试频率");
    testLayout->addWidget(bt_testFre);

    mainLayout->addWidget(testGroupBox,1);
}

void otherwidget::setupSlots()
{
    connect(bt_convert,&QPushButton::clicked,this,&otherwidget::bt_convert_clicked);
    connect(bt_testFre,&QPushButton::clicked,this,&otherwidget::bt_testFre_clicked);
}

void otherwidget::bt_convert_clicked()
{
    pEdit_output->clear();
    QString register0 = ledit_register0->text();
    QString register1 = ledit_register1->text();
    QString register2 = ledit_register2->text();
    QString register3 = ledit_register3->text();
    if(register0.isEmpty() || register1.isEmpty() || register2.isEmpty())
        return;

    bool ok;
    uint32_t u32_register0 = register0.toUInt(&ok,16);
    uint32_t u32_register1 = register1.toUInt(&ok,16);
    uint32_t u32_register2 = register2.toUInt(&ok,16);
    uint32_t u32_register3 = register3.toUInt(&ok,16);

    if(static_cast<uint8_t>((u32_register1 >> 16) & 0x80) == 0)
        pEdit_output->appendPlainText("调制信号为: FSK");
    else
        pEdit_output->appendPlainText("调制信号为: ASK");
    double freq = RegisValToFreq(static_cast<uint16_t>(u32_register0),static_cast<uint16_t>(u32_register0 >> 16),static_cast<uint8_t>(u32_register1 >>7));
    pEdit_output->appendPlainText(QString("频率:%1 MHZ").arg(freq,0,'f',8));
    uint16_t baud_register = static_cast<uint16_t>(u32_register2);
    double baud = RegisValBRG(baud_register);
    pEdit_output->appendPlainText(QString("波特率:%1").arg(baud,0,'f',4));

    /*计算输出功率*/
    uint16_t ASKCON = static_cast<uint16_t>(u32_register1 >> 16);
    uint8_t  AML = static_cast<uint8_t>((ASKCON >> 8) & 0x1F);
    uint8_t  AMH = static_cast<uint8_t>(ASKCON  & 0x1F);
    uint8_t  PAPWR  = static_cast<uint8_t>((u32_register3 >> 8) & 0x7f);
    float poutwr= calcRfPout(AML, AMH, PAPWR, 127);
    pEdit_output->appendPlainText(QString("发送功率:%1").arg(poutwr,0,'f',4));

    uint8_t FSKCON = static_cast<uint8_t>(u32_register1 >> 8);
    uint8_t fdevMant = FSKCON & 0x1f;
    uint8_t fdevExp = (FSKCON >> 5) & 0x3;
    double fRef = 13800000.00;
    bool isDiv2En = 1;
    double fDEV = calculateFrequencyDeviation(fdevMant,fdevExp,fRef,isDiv2En);
    pEdit_output->appendPlainText(QString("单边频偏:%1").arg(fDEV,0,'f',4));
}

void otherwidget::bt_testFre_clicked()
{
    QFuture<QByteArray> future;
    //使用QtConcurrent 在后台线程执行取反
    future= QtConcurrent::run(this,&otherwidget::changeTestProcess);
    //监听任务完成信号
    QFutureWatcher<QByteArray> *watcher = new QFutureWatcher<QByteArray>(this);

    connect(watcher,&QFutureWatcher<QByteArray>::finished,[=]()
    {
        QByteArray dat = future.result();
        if(!dat.isEmpty())
            QMetaObject::invokeMethod(m_serialWorker,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
        watcher->deleteLater();
    });
    watcher->setFuture(future);
}

double otherwidget::RegisValToFreq(uint16_t FREQCON0, uint16_t FREQCON1, bool FIXDIV_DIV2_EN)
{
    uint32_t FCFRAC = (((FREQCON1 & 0x3FF) << 9) | ((FREQCON0 >> 7) & 0xFFFF)) & 0x7FFFF;
    uint8_t FCINT = (FREQCON1 >> 10) & 0xFF;
    double Freq = (double)(1.0f/(1 + FIXDIV_DIV2_EN)) * 27.6f * ((double)FCINT + (double)(FCFRAC / 524288.0f));
    return Freq;
}

double otherwidget::RegisValBRG(uint16_t baud)
{
    uint8_t PRESC = static_cast<uint8_t>((baud >> 11) & 0x7);//取11-13位
    uint16_t MAINSC = static_cast<uint16_t>(baud & 0x7FF);//取0-10位
    double tmp = (13800000)/(pow(2.0,PRESC));
    double tmp1 = (pow(2.0,11) + MAINSC) / pow(2.0,12);
    double res = tmp * tmp1 * (0.0078128);
    //uint16_t res = (13800000)/(pow(2.0,PRESC)) * ((pow(2.0,11) + MAINSC) / pow(2.0,12)) * (1/128);
    return res;
}

/**
 * @brief 直接套用手册经验公式计算预期输出功率
 * @param aml          ASKCON 寄存器 AML 参数
 * @param amh          ASKCON 寄存器 AMH 参数
 * @param pa_power     当前 PA 功率配置值
 * @param pa_power_max PA 功率寄存器最大值（如 127 或芯片推荐值）
 * @return 预期输出功率 POUT (dBm)
 */
//float otherwidget::calcRfPout(uint8_t aml, uint8_t amh, uint8_t pa_power, uint8_t pa_power_max)
//{
//    uint8_t rampinglevel = qAbs(amh - aml);

//    // 严格对应公式: POUT = 10 + (-0.25)*(PA_MAX - PA) + 20*log10(rampinglevel/31)
//    return (10.0 + (-0.25) * (pa_power_max - pa_power) + 20.0 * std::log10(rampinglevel / 31.0));
//}
#include <cmath>
#include <limits>
#include <QtGlobal> // for qAbs

float otherwidget::calcRfPout(uint8_t aml, uint8_t amh, uint8_t pa_power, uint8_t pa_power_max)
{
    // 1. 计算斜坡幅度
    uint8_t rampinglevel = qAbs(amh - aml);

    // 2. 【关键修复】处理 rampinglevel 为 0 的情况
    // 公式中 20 * log10(0) 会趋向负无穷 (-inf)。
    // 在实际硬件中，这通常意味着功率被切断或无效。
    if (rampinglevel == 0) {
        // 返回负无穷表示功率关闭，或者根据业务逻辑返回 0.0f
        return -std::numeric_limits<float>::infinity();
    }

    // 3. 【性能优化】使用查找表 (LUT) 避免实时计算 log10
    // 公式中的 rampinglevel 范围通常是 0-31 (5-bit 寄存器)
    // 预计算: 20.0 * log10(i / 31.0)
    static const float log10_table[] = {
        -std::numeric_limits<float>::infinity(), // 0 (Index 0)
        -29.83f, // 1
        -23.82f, // 2
        -20.85f, // 3
        -18.82f, // 4
        -17.29f, // 5
        -16.05f, // 6
        -15.01f, // 7
        -14.10f, // 8
        -13.30f, // 9
        -12.59f, // 10
        -11.96f, // 11
        -11.38f, // 12
        -10.86f, // 13
        -10.37f, // 14
        -9.92f,  // 15
        -9.50f,  // 16
        -9.10f,  // 17
        -8.73f,  // 18
        -8.38f,  // 19
        -8.05f,  // 20
        -7.73f,  // 21
        -7.44f,  // 22
        -7.16f,  // 23
        -6.89f,  // 24
        -6.64f,  // 25
        -6.40f,  // 26
        -6.17f,  // 27
        -5.95f,  // 28
        -5.74f,  // 29
        -5.54f,  // 30
        0.0f     // 31 (Index 31) -> log10(1) = 0
    };

    // 确保索引不越界 (虽然 uint8_t 最大 255，但公式分母是 31，暗示最大有效值为 31)
    // 如果输入值大于 31，我们取最大值 31 对应的系数，或者根据需求处理
    uint8_t index = (rampinglevel > 31) ? 31 : rampinglevel;

    float rampTerm = log10_table[index];

    // 4. 计算功率步进项
    // 公式: (-0.25) * (PA_MAX - PA)
    float powerStepTerm = -0.25f * static_cast<float>(pa_power_max - pa_power);

    // 5. 返回最终结果
    return 10.0f + powerStepTerm + rampTerm;
}
void otherwidget::showNotification(QWidget *parent, const QString &message, int duration)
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

QByteArray otherwidget::changeTestProcess()
{
    uint8_t freCount = 0;
    //3.获取多少种路径
    QStringList filePathPat;
    QByteArray dat;
 /*写入频率格式*/
    if(!ledit_path1->text().isEmpty())
    {
        freCount++;
        filePathPat.append(ledit_path1->text());
    }
    if(!ledit_path2->text().isEmpty())
    {
        freCount++;
        filePathPat.append(ledit_path2->text());
    }
    if(freCount == 0)
    {
        showNotification(this,"请输入频率路径",300);
        return nullptr;
    }
    dat.append(static_cast<uint8_t>(EVETN_CODE_KEYCODE));//钥匙功能码
    dat.append(static_cast<uint8_t>(CMD_KEYCODE_Test));//配置命令码
    dat.append(freCount);
    uint8_t sameCount = static_cast<uint8_t>(ledit_ContinuesameFre->text().toUInt());
    dat.append(sameCount);
    uint16_t time = static_cast<uint16_t>(ledit_interValTime->text().toUInt());
    dat.append(static_cast<uint16_t>(time));
    dat.append(static_cast<uint16_t>(time >> 8));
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
    return dat;
    qDebug() << dat.size();
}

double otherwidget::calculateFrequencyDeviation(uint8_t fdevMant, uint8_t fdevExp, double fRef, bool isDiv2En)
{
    // 1. 计算分子: FDEVMANT * 2^FDEVEXP (使用位运算 1ULL << fdevExp)
    double numerator = fdevMant * (1ULL << fdevExp);

    // 2. 计算分母1: 2^16 = 65536
    const double denominator1 = 65536.0;

    // 3. 计算分母2: (1 + FIXDIV_DIV2_EN)
    double denominator2 = isDiv2En ? 2.0 : 1.0;

    // 4. 代入公式计算
    double fDev = (numerator / denominator1) * (fRef / denominator2);

    return fDev;
}

