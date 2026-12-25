#include "asmwidget.h"
#include <QHBoxLayout>
#include <QRegularExpression>
#include <QFutureWatcher>
#include <QtConcurrent/QtConcurrentRun>
#include <QMessageBox>
#include <QFileDialog>
asmwidget::asmwidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupSlots();
}

void asmwidget::setupUI()
{
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(10, 0, 10, 0);

    ptextEdit_input = new QPlainTextEdit();
    ptextEdit_output = new QPlainTextEdit();
    ptextEdit_output->setReadOnly(true);

    QVBoxLayout *CanshuLayout = new QVBoxLayout();
    Ret = new QComboBox();
    QStringList RetName = {"NULL","u8","u16","u32","rfloat24","float"};
    Ret->addItems(RetName);


    QStringList RegisterName = {"NULL","R0L","R0H","R0","R1L","R1H","R1","R2L","R2H","R2","R4","R5","R6"};
    ItemManage.m_items = RegisterName;

    CanShu_1 = new QComboBox();
    CanShu_2 = new QComboBox();
    CanShu_3 = new QComboBox();
    CanShu_4 = new QComboBox();
    CanShu_5 = new QComboBox();
    CanShu_6 = new QComboBox();

    CanShu_1->addItems(RegisterName);
    CanShu_2->setDisabled(true);
    CanShu_3->setDisabled(true);
    CanShu_4->setDisabled(true);
    CanShu_5->setDisabled(true);
    CanShu_6->setDisabled(true);

    memset(ItemManage.used_Index,0,6);
    ItemManage.len = 0;

    modeCheckBox = new QCheckBox();
    modeCheckBox->setText("ULP转换请勾选");
    CanshuLayout->addWidget(modeCheckBox);
    CanshuLayout->addWidget(Ret);
    CanshuLayout->addWidget(CanShu_1);
    CanshuLayout->addWidget(CanShu_2);
    CanshuLayout->addWidget(CanShu_3);
    CanshuLayout->addWidget(CanShu_4);
    CanshuLayout->addWidget(CanShu_5);
    CanshuLayout->addWidget(CanShu_6);

//    shareScrolBar = new QScrollBar();
//    ptextEdit_input->verticalScrollBar()->setParent(nullptr);
//    ptextEdit_input->setVerticalScrollBar(ptextEdit_output->verticalScrollBar());
//    ptextEdit_output->verticalScrollBar()->setParent(nullptr);
//    ptextEdit_output->setVerticalScrollBar(shareScrolBar);

    mainLayout->addWidget(ptextEdit_input,50);
    mainLayout->addLayout(CanshuLayout,5);
    mainLayout->addWidget(ptextEdit_output,50);
//    mainLayout->addWidget(shareScrolBar,5);
}
// 2. 定义同步逻辑
auto syncBottom = [](QScrollBar *source, QScrollBar *target) {
    int currentVal = source->value();
    int currentMax = source->maximum();

    // 核心逻辑：
    // 如果 source 已经滚到底部 (value == max)
    // 则强制 target 也滚到底部 (setValue target 的 max)
    // 否则，同步两者的数值
    if (currentVal == currentMax) {
        target->setValue(target->maximum());
    } else {
        target->setValue(currentVal);
    }
};

void asmwidget::setupSlots()
{
    connect(ptextEdit_input,&QPlainTextEdit::textChanged,this,&asmwidget::ptextEdit_input_TextChange);
    connect(CanShu_1,&QComboBox::currentTextChanged,this,&asmwidget::CanShu1_CurrentIndexChanged);
    connect(CanShu_2,&QComboBox::currentTextChanged,this,&asmwidget::CanShu2_CurrentIndexChanged);
    connect(CanShu_3,&QComboBox::currentTextChanged,this,&asmwidget::CanShu3_CurrentIndexChanged);
    connect(CanShu_4,&QComboBox::currentTextChanged,this,&asmwidget::CanShu4_CurrentIndexChanged);
    connect(CanShu_5,&QComboBox::currentTextChanged,this,&asmwidget::CanShu5_CurrentIndexChanged);
    connect(CanShu_6,&QComboBox::currentTextChanged,this,&asmwidget::CanShu6_CurrentIndexChanged);
    connect(Ret,&QComboBox::currentTextChanged,this,&asmwidget::Ret_CurrentIndexChanged);
    connect(modeCheckBox,&QCheckBox::stateChanged,this,&asmwidget::modeCheckBoxstateChanged);

    // 1. 设置滚动条策略
    ptextEdit_input->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ptextEdit_output->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    // 3. 连接信号槽
    // 注意：使用 sender() 动态判断是哪个滚动条触发的
    connect(ptextEdit_input->verticalScrollBar(), &QScrollBar::valueChanged, this, [this]() {
        syncBottom(ptextEdit_input->verticalScrollBar(), ptextEdit_output->verticalScrollBar());
    });

    connect(ptextEdit_output->verticalScrollBar(), &QScrollBar::valueChanged, this, [this]() {
        syncBottom(ptextEdit_output->verticalScrollBar(), ptextEdit_input->verticalScrollBar());
    });
}



void asmwidget::updateOtherComboBoxes(QComboBox *source,uint8_t len)
{
    QStringList RegisterName;
    uint8_t j;
    for (uint8_t i = 0; i < ItemManage.m_items.length() ; i++)
    {
        for( j = 0; j < len; j++)
        {
            if(i == ItemManage.used_Index[j])
            {
                break;
            }
        }
        if(j == len)
        {
            RegisterName.append(ItemManage.m_items.at(i));
        }
    }
    source->setUpdatesEnabled(false);
    source->blockSignals(true);
    source->clear();
    source->addItems(RegisterName);
    source->setDisabled(false);
    source->blockSignals(false);
    source->setUpdatesEnabled(true);
}

void asmwidget::ptextEdit_input_TextChange()
{
    if(modeCheckBox->checkState() == Qt::Unchecked)
    {
        QStringList FunNameList;
        QStringList TextList;
        QStringList VariableList;
        QList<QString> Registerlist;
        QString NameString;
        ptextEdit_output->clear();
        QString text = ptextEdit_input->toPlainText();
        QStringList lines = text.split('\n');
        QRegularExpression labelRegex(R"((\w+_\w+:))");
//        QRegularExpression instructionRegex(R"(\b([a-zA-Z\.]+\s+[^\s;]+(?:\s+[^\s;]+)*)\b)");
        QRegularExpression instructionRegex(R"(\b([a-zA-Z\.]+\s+[^\s;]+(?:\s+[^\s;]+)*))");
        for(int i = 0; i<lines.size(); i++)
        {
            QString line = lines.at(i);
            line.remove(QRegularExpression(";.*$")); // 去掉注释部分
            line.replace("SP", "R7");

     //添加后面的函数
            if(line.contains("CALL"))
            {
               QStringList part = line.split(' ',Qt::SkipEmptyParts);
               if(!FunNameList.contains(part[2]))
               {
                   FunNameList.append(part[2]);
               }
               line.replace("CALL", "FCALL");
            }
            if(i == 0 && lines.at(i).contains("sub"))
            {
                   QRegularExpression funcRegex(R"(sub_\w+)");
                   QRegularExpressionMatch match = funcRegex.match(line);

                   if (match.hasMatch())
                   {
                       QString functionName = match.captured();  // 捕获到的是 "sub_6892:"

                       if(Ret->currentText() == "NULL")
                       {
                           NameString = (QString("assembly void %1(").arg(functionName));
                       }
                       else if(Ret->currentText() == "u8")
                       {
                           NameString = (QString("assembly uint8_t chess_storage(R0L) %1(").arg(functionName));
                       }
                       else if(Ret->currentText() == "u16")
                       {
                           NameString = (QString("assembly uint16_t chess_storage(R0) %1(").arg(functionName));
                       }
                       else if(Ret->currentText() == "u32")
                       {
                           NameString = (QString("assembly uint32_t %1(").arg(functionName));
                       }
                       else
                       {
                            NameString = (QString("assembly %1 %2(").arg(Ret->currentText())
                                                                    .arg(functionName));
                       }

                       if(ItemManage.len)
                       {
                           QStringList Arglist;
                           for(uint8_t i = 0; i < ItemManage.len; i++)
                           {
                                if(ItemManage.m_items.at(ItemManage.used_Index[i]) == "R4" ||
                                        ItemManage.m_items.at(ItemManage.used_Index[i]) == "R5" ||
                                        ItemManage.m_items.at(ItemManage.used_Index[i]) == "R6")
                                {

                                    Arglist.append(QString("uint8_t* chess_storage(%1) %1_frame").arg(ItemManage.m_items.at(ItemManage.used_Index[i])));
                                }
                                else if(ItemManage.m_items.at(ItemManage.used_Index[i]) == "R0" ||
                                        ItemManage.m_items.at(ItemManage.used_Index[i]) == "R1" ||
                                        ItemManage.m_items.at(ItemManage.used_Index[i]) == "R2")
                                {
                                    Arglist.append(QString("uint16_t chess_storage(%1) %1_data").arg(ItemManage.m_items.at(ItemManage.used_Index[i])));
                                }
                                else
                                {
                                    Arglist.append(QString("uint8_t chess_storage(%1) %1_data").arg(ItemManage.m_items.at(ItemManage.used_Index[i])));
                                }
                           }
                           for(uint8_t i = 0; i < ItemManage.len; i++)
                           {
                               if(i != (ItemManage.len -1))
                               {
                                   NameString =NameString + Arglist.at(i) + ",";
                               }
                               else
                               {
                                   NameString =NameString + Arglist.at(i) + ")";
                               }
                           }
                       }
                       else
                       {
                           NameString =NameString + ")";
                       }
                   }
            }
            else if(i == 0)
            {

            }
            else
            {
                // 正则1：匹配标签名（如 loc_68A8:）

                   QRegularExpressionMatch labelMatch = labelRegex.match(line);
                   if (labelMatch.hasMatch()) {
                       QString labelName = labelMatch.captured(1); // 捕获到的是 "loc_68A8"
                       TextList.append(labelName);
                   }

                   // 正则2：匹配汇编指令（如 MOV.w   R5, R0）
                   QRegularExpressionMatch instructionMatch = instructionRegex.match(line);
                   if (instructionMatch.hasMatch()) {
                       QString instruction = instructionMatch.captured(1).trimmed();
                       if(instruction.contains("MOV") || instruction.contains("XOR") || instruction.contains("CMP") || instruction.contains("CBNE") || \
                            instruction.contains("AND") || instruction.contains("TBNE") || instruction.contains("OR") || instruction.contains("TBEQ")
                            || instruction.contains("TST.b") || instruction.contains("CBEQ") || instruction.contains("ADD.b"))
                       {
                           bool addTestFlag = false;
                           if(instruction.contains("["))
                           {
                               addTestFlag = true;
                               int index = instruction.indexOf("[");
                               instruction.remove(index,1);
                           }
                           if(instruction.contains("]"))
                           {
                               int index = instruction.indexOf("]");
                               instruction.remove(index,1);
                           }
                           if(addTestFlag == true)
                           {
                               instruction.append("//此处可能是绝对地址变量或数组");
                           }

                           if(instruction.contains("MOV.w") && instruction.contains("#"))
                           {
                               if(instruction.contains("R4") || instruction.contains("R5") || instruction.contains("R6"))
                               {
                                   if(!instruction.contains("@"))
                                   {
                                       instruction.append("//此处可能是一个变量地址");
                                   }
                               }
                           }
                       }
                       else if(instruction.contains("TST") && instruction.contains("#0xFFFF"))
                       {
                            instruction.replace("#0xFFFF","#-1");
                       }
                       // 遍历 QMap，替换所有 key
                       for (auto it = registerMap.begin(); it != registerMap.end(); ++it)
                       {
                           QString key = it.key();
                           if(instruction.contains(key))
                           {
                                Registerlist.append(it.key());
                           }
//                           QString key = it.key();
//                           QString value = it.value();
//                           instruction = instruction.replace(key, value);
                       }

//                       if(instruction.contains("[0x190]") || instruction.contains("0x190"))
//                       {
//                           instruction = instruction.replace("[0x190]", "g_b_InCriticalSection");
//                           instruction = instruction.replace("0x190", "g_b_InCriticalSection");
//                           if(!VariableList.contains("g_b_InCriticalSection"))
//                           {
//                                VariableList.append("g_b_InCriticalSection");
//                           }
//                       }
//                       else if(instruction.contains("[0x191]"))
//                       {
//                           instruction = instruction.replace("[0x191]", "g_b_NMI_occurred");
//                           if(!VariableList.contains("g_b_NMI_occurred"))
//                           {
//                                VariableList.append("g_b_NMI_occurred");
//                           }

//                       }

                       TextList.append("  "+instruction);
                   }
                   if(line.contains("RET"))
                   {
                       TextList.append("  RET");
                   }
            }
        }
        ptextEdit_output->appendPlainText(NameString);
        ptextEdit_output->appendPlainText("{");
        ptextEdit_output->appendPlainText("asm_begin");
        for (uint8_t i = 0; i< FunNameList.length();i++)
        {
            ptextEdit_output->appendPlainText("  .undef global text  " + FunNameList.at(i));
        }
        if(VariableList.length() || Registerlist.length())
        {
            ptextEdit_output->appendPlainText("");
            for (uint8_t i = 0; i< VariableList.length();i++)
            {
                ptextEdit_output->appendPlainText("  .undef global data  " + VariableList.at(i));
            }

            Registerlist.removeDuplicates();
            for (uint8_t i = 0; i< Registerlist.length();i++)
            {
                ptextEdit_output->appendPlainText("  .undef global data  " + Registerlist.at(i));
            }
        }
        ptextEdit_output->appendPlainText("asm_text");
        for (uint16_t j = 0; j< TextList.length();j++)
        {
            ptextEdit_output->appendPlainText(TextList.at(j));
        }
        ptextEdit_output->appendPlainText("asm_end");
        ptextEdit_output->appendPlainText("}");
    }
    else
    {
        ptextEdit_output->clear();
        QString text = ptextEdit_input->toPlainText();
        QStringList lines = text.split('\n');
        QStringList ret;
        ret.append("#include \"types.h\"");
        ret.append("#include \"defs.h\"");


        ret.append("#if   defined(HT2E_INIT)");
        ret.append("#elif defined(HT3_INIT)");
        ret.append("#elif defined(HTPRO_INIT)");
        ret.append("#elif defined(HTAES_INIT)");
        ret.append("#elif defined(GENERIC_TRANSPONDER)");
        ret.append("#elif defined(ULPEE_DELIVERY_DEFAULTS)");
        ret.append("#else");
        ret.append("#warning \"No initialization of transponder related ULPEE memory selected.\"");
        ret.append("#endif");
        ret.append("#define LFTEN  0x00000001");
        ret.append("#define LFTDIS 0x00000000");
        for(int i = 0; i<lines.size(); i++)
        {
            QStringList RowDat = lines.at(i).split("=");
            bool OK;
            int startAddr = RowDat.at(0).toInt(&OK,16);
            QStringList Dat = RowDat.at(1).split(QRegularExpression("\\s+"),Qt::SkipEmptyParts);
            for (uint8_t j = 0; j < Dat.length(); j++)
            {
                QString u32Dat = " 0x" + Dat.at(j) + ";";
                if(startAddr != 0x1FF)
                {
                    ret.append(QString("ulp32_t  chess_storage(ULP:0x%1) EE_PAGE%1 =").arg(startAddr,0,16,QChar('0')) + u32Dat.toLower());
                }
                else
                {
                    QString tmp1 = "ulp32_t  chess_storage(ULP:0x1FF) EE_PAGE1FF = " + u32Dat.toLower();
                    ret.append(tmp1);
                }
                startAddr++;
            }
        }
        ret.append("ulp32_t  chess_storage(ULP:0x3D0) ULP_3D0 = 0x00000090;");
        ret.append("/*LF_HF_CONFIG */");
        ret.append("ulp32_t  chess_storage(ULP:0x3D1) Warmboot = 0x00000000;");
        ret.append("/*EROM写入权限*/");
        ret.append("ulp32_t  chess_storage(ULP:0x3D3) Jurisdiction = 0x00000080;");
        ret.append("ulp32_t  chess_storage(ULP:0x3D4) ULP_3D4 = 0x00007444;");
//批量写入 + 暂停更新
//        for(int i = 0; i < ret.length();i++)
//        {
//            ptextEdit_output->setUpdatesEnabled(false);
//            ptextEdit_output->blockSignals(true);
//            ptextEdit_output->appendPlainText(ret.at(i));

//            ptextEdit_output->blockSignals(false);
//            ptextEdit_output->setUpdatesEnabled(true);
//        }
//使用QTextCursor批量写入
        QTextCursor cursor = ptextEdit_output->textCursor();
        cursor.movePosition(QTextCursor::End);
        //拼接数据
        QString Resulttext = ret.join('\n') + '\n';
        //一次性插入
        cursor.insertText(Resulttext);
        //滚动到底部
        ptextEdit_output->setTextCursor(cursor);
        ptextEdit_output->ensureCursorVisible();


        int result = QMessageBox::question(this, "是否另存为", "确定保存文件,自动保存到桌面",
                                        QMessageBox::Yes | QMessageBox::No);
        // 根据用户的选择来决定是否继续执行
        if (result != QMessageBox::Yes)
        {
            return; // 如果用户选择 "否"，则退出程序
        }
        //创建工程并回写
        QString fileName = "C:/Users/cg/Desktop/trpee.c";
        QFile NewFile(fileName);
         if(!NewFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
        {
            return;
        }
        QTextStream ts(&NewFile);
        ts.setCodec("UTF-8");
        ts << ret.join('\n');
        NewFile.close();
    }
}

void asmwidget::CanShu1_CurrentIndexChanged(QString select)
{
    if(select == "NULL")
    {
        int index = ItemManage.m_items.indexOf(select);
        if(index != ItemManage.used_Index[0])
        {
            ItemManage.used_Index[0] = 0;
            memset(&ItemManage.used_Index[1],0,5);
            ItemManage.len = 0;
            CanShu_2->setDisabled(true);
            CanShu_3->setDisabled(true);
            CanShu_4->setDisabled(true);
            CanShu_5->setDisabled(true);
            CanShu_6->setDisabled(true);
            ptextEdit_input_TextChange();
        }
    }
    else
    {
        int index = ItemManage.m_items.indexOf(select);
        if(index != ItemManage.used_Index[0])
        {
            ItemManage.used_Index[0] = index;
            ItemManage.len = 1;
            memset(&ItemManage.used_Index[2],0,4);
            updateOtherComboBoxes(CanShu_2,1);
            CanShu_3->setDisabled(true);
            CanShu_4->setDisabled(true);
            CanShu_5->setDisabled(true);
            CanShu_6->setDisabled(true);
            ptextEdit_input_TextChange();
        }
    }
}

void asmwidget::CanShu2_CurrentIndexChanged(QString select)
{
    if(select == "NULL")
    {
        ItemManage.used_Index[1] = 0;
        ItemManage.len = 1;
        memset(&ItemManage.used_Index[2],0,4);
        CanShu_3->setDisabled(true);
        CanShu_4->setDisabled(true);
        CanShu_5->setDisabled(true);
        CanShu_6->setDisabled(true);
    }
    else
    {
        int index = ItemManage.m_items.indexOf(select);
        ItemManage.used_Index[1] = index;
        ItemManage.len = 2;
        memset(&ItemManage.used_Index[3],0,3);
        updateOtherComboBoxes(CanShu_3,2);
        CanShu_4->setDisabled(true);
        CanShu_5->setDisabled(true);
        CanShu_6->setDisabled(true);
        ptextEdit_input_TextChange();
    }
}

void asmwidget::CanShu3_CurrentIndexChanged(QString select)
{
    if(select == "NULL")
    {
        ItemManage.used_Index[2] = 0;
        ItemManage.len = 2;
        memset(&ItemManage.used_Index[3],0,3);
        CanShu_4->setDisabled(true);
        CanShu_5->setDisabled(true);
        CanShu_6->setDisabled(true);
    }
    else
    {
        int index = ItemManage.m_items.indexOf(select);
        ItemManage.used_Index[2] = index;
        ItemManage.len = 3;
        memset(&ItemManage.used_Index[4],0,2);
        updateOtherComboBoxes(CanShu_4,3);
        CanShu_5->setDisabled(true);
        CanShu_6->setDisabled(true);
        ptextEdit_input_TextChange();
    }
}

void asmwidget::CanShu4_CurrentIndexChanged(QString select)
{
    if(select == "NULL")
    {
        ItemManage.used_Index[3] = 0;
        ItemManage.len = 3;
        memset(&ItemManage.used_Index[4],0,2);
        CanShu_5->setDisabled(true);
        CanShu_6->setDisabled(true);
    }
    else
    {
        int index = ItemManage.m_items.indexOf(select);
        ItemManage.used_Index[3] = index;
        ItemManage.len = 4;
        memset(&ItemManage.used_Index[5],0,1);
        updateOtherComboBoxes(CanShu_5,4);
        CanShu_6->setDisabled(true);
        ptextEdit_input_TextChange();
    }
}

void asmwidget::CanShu5_CurrentIndexChanged(QString select)
{
    if(select == "NULL")
    {
        ItemManage.used_Index[4] = 0;
        ItemManage.len = 4;
        memset(&ItemManage.used_Index[4],0,2);
        CanShu_6->setDisabled(true);
    }
    else
    {
        int index = ItemManage.m_items.indexOf(select);
        ItemManage.len = 5;
        ItemManage.used_Index[4] = index;
        updateOtherComboBoxes(CanShu_6,5);
        ptextEdit_input_TextChange();
    }
}

void asmwidget::CanShu6_CurrentIndexChanged(QString select)
{
    if(select == "NULL")
    {
        ItemManage.used_Index[5] = 0;
        ItemManage.len = 5;
        memset(&ItemManage.used_Index[4],0,2);
        CanShu_6->setDisabled(true);
    }
    else
    {
        ItemManage.len = 6;
        ptextEdit_input_TextChange();
    }
}

void asmwidget::Ret_CurrentIndexChanged(QString select)
{
    Q_UNUSED(select);
    ptextEdit_input_TextChange();
}

void asmwidget::modeCheckBoxstateChanged(int statue)
{
    if(statue == Qt::Checked)
    {
        CanShu_1->setDisabled(true);
        CanShu_2->setDisabled(true);
        CanShu_3->setDisabled(true);
        CanShu_4->setDisabled(true);
        CanShu_5->setDisabled(true);
        CanShu_6->setDisabled(true);
    }
    else
    {
        CanShu_1->setDisabled(false);
        CanShu_2->setDisabled(false);
        CanShu_3->setDisabled(false);
        CanShu_4->setDisabled(false);
        CanShu_5->setDisabled(false);
        CanShu_6->setDisabled(false);
    }
}

