#include "calwidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <cmath>
#include <QRegularExpression>
CalWidget::CalWidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupSlots();
}

void CalWidget::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    //分区1
    Float24GroupBox = new QGroupBox(this);
    Float24GroupBox->setTitle("Flaot24计算");
    QHBoxLayout *Flaot24Layout = new QHBoxLayout(Float24GroupBox);

    QVBoxLayout *layout = new QVBoxLayout();

    output = new QPlainTextEdit();


    QHBoxLayout *registerLayout = new QHBoxLayout();

    lb_1 = new QLabel(Float24GroupBox);
    lb_1->setText("高8位:");
    registerLayout->addWidget(lb_1);

    ledit_8 = new QLineEdit(Float24GroupBox);
    registerLayout->addWidget(ledit_8);
    layout->addLayout(registerLayout);

    QHBoxLayout *register2Layout = new QHBoxLayout();
    lb_2 = new QLabel(Float24GroupBox);
    lb_2->setText("低16位:");
    register2Layout->addWidget(lb_2);

    ledit_16 = new QLineEdit(Float24GroupBox);
    register2Layout->addWidget(ledit_16);
    layout->addLayout(register2Layout);

    QHBoxLayout *register3Layout = new QHBoxLayout();
    lb_3 = new QLabel(Float24GroupBox);
    lb_3->setText("Float:");
    register3Layout->addWidget(lb_3);

    ledit_float24 = new QLineEdit(Float24GroupBox);
    ledit_float24->setPlaceholderText("输入十进制浮点数(例: -7.9432)");
    QRegularExpression floatRegex("^-?\\d*\\.?\\d*(e[+-]?\\d+)?$");


    register3Layout->addWidget(ledit_float24);
    layout->addLayout(register3Layout);

    Flaot24Layout->addLayout(layout,2);

    mainLayout->addWidget(Float24GroupBox,1);
    Flaot24Layout->addWidget(output,5);

    nkown0GroupBox = new QGroupBox(this);
    nkown0GroupBox->setTitle("");
    mainLayout->addWidget(nkown0GroupBox,1);

    nkown1GroupBox = new QGroupBox(this);
    nkown1GroupBox->setTitle("");
    mainLayout->addWidget(nkown1GroupBox,1);
}

void CalWidget::setupSlots()
{
    connect(ledit_8,&QLineEdit::textChanged,this,&CalWidget::input_TextChange);
    connect(ledit_16,&QLineEdit::textChanged,this,&CalWidget::input_TextChange);
    connect(ledit_float24,&QLineEdit::textChanged,this,&CalWidget::Floatinput_TextChange);
}

void CalWidget::input_TextChange()
{
    QString high8Str = ledit_8->text().trimmed();
    QString low16Str = ledit_16->text().trimmed();

    if(high8Str.isEmpty() || low16Str.isEmpty())
    {
        output->clear();
        return;
    }
    bool ok;
    uint8_t exp_row = high8Str.toUInt(&ok,16);
    if(!ok)
    {
        return;
    }
    uint16_t low16 = low16Str.toUInt(&ok,16);
    if(!ok)
    {
        return;
    }

    //1.提取位域
    uint8_t sign = (low16 >> 15) & 0x01;
    uint16_t man = low16 & 0x7FFF;

    int8_t E;
    double M_base;

    //2.分段隐藏位规划计算
    E = (int8_t)exp_row - 1;
    M_base = 1.0;
    //3.计算最终值
    double M = M_base + ((double)man / 32768.0);
    double result = ldexp(M, E);

    //4.应用符号位
    if(sign)
    {
        result = -result;
    }

    //使用科学计数法，保留4位小数(例如:7.943e+00)
    QString resultStr = QString::number(result, 'e', 4);

    output->setPlainText(resultStr);
}

void CalWidget::Floatinput_TextChange(QString text)
{
    output->clear();
    if(text.isEmpty())
    {
        return;
    }
    bool ok;
    double val = text.toDouble(&ok);
    if(!ok)
    {
        output->setPlainText("ERR");
    }
    uint8_t high8;
    uint16_t low16;
    if(Float24_to_hex(val,high8,low16))
    {
        output->setPlainText(QString("%1").arg(high8,2,16,QChar('0')).toUpper());
        output->appendPlainText(QString("%1").arg(low16,4,16,QChar('0')).toUpper());
    }
    else
    {
        output->setPlainText("OVERFLOW");
    }
}

bool CalWidget::Float24_to_hex(double value, uint8_t &out_high8, uint16_t &out_low16)
{
    //1.处理特殊值(0 NaN Inf)
    if(value == 0.0)
    {
        out_high8 = 0x00;
        out_low16 = 0x0000;
        return true;
    }
    if(std::isnan(value) || std::isinf(value))
    {
        return false;
    }
    //2.提取符号
    uint8_t sign = 0;
    if(value < 0.0)
    {
        sign = 1;
        value = -value;//取绝对值
    }
    //3.科学技术拆解 (v = M_norm * 2^E_norm,其中 0.5 <= M_norm < 1.0)
    int E_norm;
    double M_norm = std::frexp(value, &E_norm);

    //4.对齐到我们的格式(V = M * 2^E,其中 1.0 <= M < 2.0)
    double M = M_norm * 2.0;
    int E = E_norm - 1;

    //5.计算8位有符号存储指数(Bias = 1)
    int E_raw = E + 1;

    //检查指数是否溢出(8位有符号补码范围: -128 到 127）
    if(E_raw < -128 || E_raw > 127)
    {
        return false;//溢出
    }

    //6.计算15位尾数整数部分(关键四舍五入)
    double M_raw_double = (M - 1.0) * 32768.0;
    int M_raw_int = static_cast<int>(std::round(M_raw_double));

    //7.处理尾数进位(Rollover)
    //如果四舍五入等于32768，说明尾数溢出了，必须向指数进位
    if(M_raw_int >= 32768)
    {
        M_raw_int = 0;
        E_raw += 1;

        //再次检查进位后的指数是否溢出
        if(E_raw > 127)
        {
            return false;//进位后依然溢出
        }
    }

    //8.组装 24位数据
    out_high8 = static_cast<uint8_t>(E_raw & 0xFF);
    out_low16 = (static_cast<uint16_t>(sign) << 15) | (static_cast<uint16_t>(M_raw_int) & 0x7FFF);
    return true;
}

