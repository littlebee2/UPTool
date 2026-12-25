#include "testfilewidget.h"
#include "QVBoxLayout"
#include "QHBoxLayout"
#include <QFileDialog>
#include <QString>
#include <QMessageBox>
#include <QDebug>
#include <QRegularExpression>
#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include "externtool.h"
#include "ulpkdulp.h"
TestFileWidget::TestFileWidget(QWidget *parent) : QWidget(parent)
{
    setupUI();
    setupSlots();
}

void TestFileWidget::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(10, 0, 10, 0);
    mainLayout->setSpacing(0);
    //分区1
    setupGroupBox = new QGroupBox(this);
    setupGroupBox->setTitle("操作区");
    QVBoxLayout *setupLayout = new QVBoxLayout(setupGroupBox);

    QHBoxLayout *FilePathLayout = new QHBoxLayout();
    bnt_chooseFilePath = new QPushButton();
    FilePathLayout->addWidget(bnt_chooseFilePath,3);
    bnt_chooseFilePath->setText("选择文件");
    lEdit_FilePath = new QLineEdit();
    FilePathLayout->addWidget(lEdit_FilePath,7);
    setupLayout->addLayout(FilePathLayout);

    QHBoxLayout *ConvertTypeLayout = new QHBoxLayout();
    bnt_startConvert = new QPushButton();
    bnt_startConvert->setText("生成测试文件");
    ConvertTypeLayout->addWidget(bnt_startConvert);

    btn_split1200 = new QPushButton();
    btn_split1200->setText("自动填充PM");
    ConvertTypeLayout->addWidget(btn_split1200);

    btn_ConvertUlp = new QPushButton();
    btn_ConvertUlp->setText("生成ULP文件");
    ConvertTypeLayout->addWidget(btn_ConvertUlp);

    setupLayout->addLayout(ConvertTypeLayout);

    mainLayout->addWidget(setupGroupBox,5);

    //分区2
    nkonwGroupBox = new QGroupBox(this);
    nkonwGroupBox->setTitle("拼接Hex");
    QVBoxLayout *HexLayout = new QVBoxLayout(nkonwGroupBox);

    QHBoxLayout *BootFilePathLayout = new QHBoxLayout();
    bt_OpenBoot = new QPushButton();
    BootFilePathLayout->addWidget(bt_OpenBoot,3);
    bt_OpenBoot->setText("选择Boot文件");
    lineEdit_OpenBoot = new QLineEdit();
    lineEdit_OpenBoot->clear();
    lineEdit_OpenBoot->setText("D:/chenrufu_manger/SVN_K2/crf/TestTool/CG-TestTool/db/erom_ide_180.hex");
    BootFilePathLayout->addWidget(lineEdit_OpenBoot,7);
    HexLayout->addLayout(BootFilePathLayout);

    QHBoxLayout *EROMFilePathLayout = new QHBoxLayout();
    bt_OpenErom = new QPushButton();
    EROMFilePathLayout->addWidget(bt_OpenErom,3);
    bt_OpenErom->setText("选择EROM文件");
    lineEdit_OpenErom = new QLineEdit();
    EROMFilePathLayout->addWidget(lineEdit_OpenErom,7);
    HexLayout->addLayout(EROMFilePathLayout);

    QHBoxLayout *ROFilePathLayout = new QHBoxLayout();
    bt_OpenRO = new QPushButton();
    ROFilePathLayout->addWidget(bt_OpenRO,3);
    bt_OpenRO->setText("选择R0文件");
    lineEdit_RO = new QLineEdit();
    ROFilePathLayout->addWidget(lineEdit_RO,7);
    HexLayout->addLayout(ROFilePathLayout);

    lineEdit_OutPut= new QLineEdit();
    lineEdit_OutPut->clear();
    lineEdit_OutPut->setText("C:/Users/cg/Desktop/Test_N29A1/");
    HexLayout->addWidget(lineEdit_OutPut);

    btn_ConvertHex = new QPushButton();
    btn_ConvertHex->setText("开始生成Hex");
    HexLayout->addWidget(btn_ConvertHex);
    mainLayout->addWidget(nkonwGroupBox,5);

}

void TestFileWidget::setupSlots()
{
    connect(bnt_chooseFilePath,&QPushButton::clicked,this,&TestFileWidget::bnt_chooseFilePath_clicked);
    connect(bnt_startConvert,&QPushButton::clicked,this,&TestFileWidget::bnt_startConvert_clicked);
    connect(btn_ConvertUlp,&QPushButton::clicked,this,&TestFileWidget::btn_ConvertUlp_clicked);
    connect(btn_split1200,&QPushButton::clicked,this,&TestFileWidget::on_btn_split1200_clicked);

    connect(bt_OpenBoot,&QPushButton::clicked,this,&TestFileWidget::on_bt_OpenBoot_clicked);
    connect(bt_OpenErom,&QPushButton::clicked,this,&TestFileWidget::on_bt_OpenErom_clicked);
    connect(bt_OpenRO,&QPushButton::clicked,this,&TestFileWidget::on_bt_OpenRO_clicked);
    connect(btn_ConvertHex,&QPushButton::clicked,this,&TestFileWidget::btn_ConvertHex_clicked);
}

void TestFileWidget::bnt_chooseFilePath_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
                this,
                tr("选择需要转换的文件"),
                "D:\\chenrufu_manger\\Project",
                tr("C源文件(*.c;*.kdulp;*map;*bin;*hex;)")
                );
    if(!fileName.isEmpty())
    {
        lEdit_FilePath->clear();
        lEdit_FilePath->setText(fileName);
    }
}

void TestFileWidget::bnt_startConvert_clicked()
{
    QString filePath = lEdit_FilePath->text();
    if(filePath.isEmpty() && filePath.contains(".c"))
    {
        qDebug() << "未选择文件";
        //QMessageBox::Warning(this,"警告","未选择文件");
        return;
    }
    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "无法打开文件";
        //QMessageBox::Warning(this,"警告","未选择文件");
        return;
    }
    QString content = file.readAll();
    file.close();

    QString modifiedContent = insertAddFun(content);

    //保存回xxx_test.c
    QFile outFile(filePath + "test" + ".c");
    if(outFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&outFile);
        out << modifiedContent;
        outFile.close();
        qDebug() << "保存输出文件成功";
    }
    else
        qDebug() << "保存输出文件失败";
}

void TestFileWidget::btn_ConvertUlp_clicked()
{
    QString filePath = lEdit_FilePath->text();
    if(filePath.isEmpty() ||
            (!filePath.contains(".kdulp") && !filePath.contains(".bin") && !filePath.contains(".hex")))
    {
        emit DebugPrintf("未选择文件或者文件类型不是.kdulp或.hex");
        return;
    }

    if(filePath.contains(".kdulp"))
    {
        QFile file(filePath);
        if(!file.open(QIODevice::ReadOnly))
        {
            qDebug() << "无法打开文件";
            //QMessageBox::Warning(this,"警告","未选择文件");
            return;
        }
        QByteArray RowDat = file.readAll();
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
        for (uint16_t i = 0; i < RowDat.length()/4; i++)
        {
            quint32 word = 0;
            for (uint8_t j = 0; j < 4; j++)
            {
                //qDebug()<<static_cast<quint32>(static_cast<uint8_t>(RowDat[i*4 + j])) << ((3 - j) * 8);
                word |= static_cast<quint32>(static_cast<unsigned char>(RowDat[i*4 + j])) << (j * 8);
            }
            if(i != 0x1FF)
            {
                ret.append(QString("ulp32_t  chess_storage(ULP:0x%1) EE_PAGE%1= 0x%2;").arg(i,0,16,QChar('0')).arg(word,8,16,QChar('0')));
            }
            else
            {
                QString tmp1 = "ulp32_t  chess_storage(ULP:0x1FF) EE_PAGE1FF = ";
                ret.append(tmp1 + QString("0x%1;").arg(word,8,16,QChar('0')));
            }
        }
        ret.append("ulp32_t  chess_storage(ULP:0x3D0) ULP_3D0 = 0x00000090;");
        ret.append("/*LF_HF_CONFIG */");
        ret.append("ulp32_t  chess_storage(ULP:0x3D1) Warmboot = 0x00000000;");
        ret.append("/*EROM写入权限*/");
        ret.append("ulp32_t  chess_storage(ULP:0x3D3) Jurisdiction = 0x00000080;");
        ret.append("ulp32_t  chess_storage(ULP:0x3D4) ULP_3D4 = 0x00007444;");

    //创建工程并回写
        QFileInfo fi(lEdit_FilePath->text());
        QString dir = fi.path();
        QString fileName = "trpee.c";
        QFile NewFile(dir + "/" +fileName);
        if(!NewFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
        {
            emit DebugPrintf("创建或打开trpee.c失败");
            return;
        }
        QTextStream ts(&NewFile);
        ts.setCodec("UTF-8");
        ts << ret.join('\n');
        NewFile.close();
        emit DebugPrintf("生成文件成功:"+dir+"/"+fileName);
    }
    else if(filePath.contains(".bin"))
    {
        QFile file(filePath);
        if(!file.open(QIODevice::ReadOnly))
        {
            qDebug() << "无法打开文件";
            //QMessageBox::Warning(this,"警告","未选择文件");
            return;
        }
        QByteArray RowDat = file.readAll();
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
        if(RowDat.length() < 0x900)
        {
            emit DebugPrintf("该文件长度小于0x900,处理失败");
            return;
        }
        for (uint16_t i = 0; i < (0x900/4); i++)
        {
            quint32 word = 0;
            for (uint8_t j = 0; j < 4; j++)
            {
                word |= static_cast<quint32>(static_cast<unsigned char>(RowDat[i*4 + j])) << (j * 8);
            }
            if((i*4) < 0x800)
            {
                if(i != 0x1FF)
                {
                    ret.append(QString("ulp32_t  chess_storage(ULP:0x%1) EE_PAGE%1 = 0x%2;").arg(i,0,16,QChar('0')).arg(word,8,16,QChar('0')));
                }
                else
                {
                    QString tmp1 = "ulp32_t  chess_storage(ULP:0x1FF) EE_PAGE1FF = ";
                    ret.append(tmp1 + QString("0x%1;").arg(word,8,16,QChar('0')));
                }
            }
            else
            {
                ret.append(QString("ulp32_t  chess_storage(ULP:0x%1) EE_PAGE%1 = 0x%2;").arg(i + 0x1C0,0,16,QChar('0')).arg(word,8,16,QChar('0')));
            }
        }

    //创建工程并回写
        QFileInfo fi(lEdit_FilePath->text());
        QString dir = fi.path();
        QString fileName = "trpee.c";
        QFile NewFile(dir + "/" +fileName);
        if(!NewFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
        {
            emit DebugPrintf("创建或打开trpee.c失败");
            return;
        }
        QTextStream ts(&NewFile);
        ts.setCodec("UTF-8");
        ts << ret.join('\n');
        NewFile.close();
        emit DebugPrintf("生成文件成功:"+dir+"/"+fileName);
    }
    else if(filePath.contains(".hex"))
    {
        const QString dst = UlptoKdulp::defaultKdulpPath(filePath);
        const UlptoKdulpResult r = UlptoKdulp::convertFile(filePath);
        if (!r.ok) {
            emit DebugPrintf("转换失败");
            return;
        }

        if (!UlptoKdulp::writeFile(dst, r.data)) {
            emit DebugPrintf("输出kdulp失败");
            return;
        }
        else
        {
            QFile file(dst);
            if(!file.open(QIODevice::ReadOnly))
            {
                qDebug() << "无法打开文件";
                //QMessageBox::Warning(this,"警告","未选择文件");
                return;
            }
            QByteArray RowDat = file.readAll();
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
            for (uint16_t i = 0; i < RowDat.length()/4; i++)
            {
                quint32 word = 0;
                for (uint8_t j = 0; j < 4; j++)
                {
                    //qDebug()<<static_cast<quint32>(static_cast<uint8_t>(RowDat[i*4 + j])) << ((3 - j) * 8);
                    word |= static_cast<quint32>(static_cast<unsigned char>(RowDat[i*4 + j])) << (j * 8);
                }
                if(i != 0x1FF)
                {
                    ret.append(QString("ulp32_t  chess_storage(ULP:0x%1) EE_PAGE%1= 0x%2;").arg(i,0,16,QChar('0')).arg(word,8,16,QChar('0')));
                }
                else
                {
                    QString tmp1 = "ulp32_t  chess_storage(ULP:0x1FF) EE_PAGE1FF = ";
                    ret.append(tmp1 + QString("0x%1;").arg(word,8,16,QChar('0')));
                }
            }
            ret.append("ulp32_t  chess_storage(ULP:0x3D0) ULP_3D0 = 0x00000090;");
            ret.append("/*LF_HF_CONFIG */");
            ret.append("ulp32_t  chess_storage(ULP:0x3D1) Warmboot = 0x00000000;");
            ret.append("/*EROM写入权限*/");
            ret.append("ulp32_t  chess_storage(ULP:0x3D3) Jurisdiction = 0x00000080;");
            ret.append("ulp32_t  chess_storage(ULP:0x3D4) ULP_3D4 = 0x00007444;");

        //创建工程并回写
            QFileInfo fi(lEdit_FilePath->text());
            QString dir = fi.path();
            QString fileName = "trpee.c";
            QFile NewFile(dir + "/" +fileName);
            if(!NewFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
            {
                emit DebugPrintf("创建或打开trpee.c失败");
                return;
            }
            QTextStream ts(&NewFile);
            ts.setCodec("UTF-8");
            ts << ret.join('\n');
            NewFile.close();
            emit DebugPrintf("生成文件成功:"+dir+"/"+fileName);
        }
    }
}

void TestFileWidget::on_bt_OpenBoot_clicked()
{
    QString patch = selectHexFile();
    qDebug()<<patch;
    if(patch != "")
    {
        lineEdit_OpenBoot->clear();
        lineEdit_OpenBoot->setText(patch);
        QFile file(patch);

        if (!file.open(QIODevice::ReadOnly))
        {
            qDebug() << "无法打开文件:" << patch;
            return; // 或处理错误
        }
        QByteArray dat = file.readAll(); // 读取整个文件到QByteArray中
        file.close(); // 关闭文件（虽然QFile的析构函数也会关闭它
    }
}

void TestFileWidget::on_bt_OpenErom_clicked()
{
    QString patch = selectHexFile();
    qDebug()<<patch;
    if(patch != "")
    {
        lineEdit_OpenErom->clear();
        lineEdit_OpenErom->setText(patch);
        QFile file(patch);

        if (!file.open(QIODevice::ReadOnly))
        {
            qDebug() << "无法打开文件:" << patch;
            return; // 或处理错误
        }
        QByteArray dat = file.readAll(); // 读取整个文件到QByteArray中
        file.close(); // 关闭文件（虽然QFile的析构函数也会关闭它
    }
}

void TestFileWidget::on_bt_OpenRO_clicked()
{
    QString patch = selectHexFile();
    qDebug()<<patch;
    if(patch != "")
    {
        lineEdit_RO->clear();
        lineEdit_RO->setText(patch);
        QFile file(patch);

        if (!file.open(QIODevice::ReadOnly))
        {
            qDebug() << "无法打开文件:" << patch;
            return; // 或处理错误
        }
        QByteArray dat = file.readAll(); // 读取整个文件到QByteArray中
        file.close(); // 关闭文件（虽然QFile的析构函数也会关闭它
    }
}

void TestFileWidget::btn_ConvertHex_clicked()
{
    if(lineEdit_OpenBoot->text().isEmpty() || lineEdit_OpenErom->text().isEmpty() || lineEdit_RO->text().isEmpty() || lineEdit_OutPut->text().isEmpty())
    {
        emit DebugPrintf("存在路径为空的情况");
        return;
    }
    QString BootPath = lineEdit_OpenBoot->text();
    QString EromPath = lineEdit_OpenErom->text();
    QString R0Path = lineEdit_RO->text();
    QString OutputPath = lineEdit_OutPut->text();
    mergeHexFiles(BootPath,EromPath,R0Path,OutputPath);

    //拷贝ULP到文件夹里，方便跑起来
    QFileInfo fileInfo(EromPath);
    QString dirPath = fileInfo.path(); // 例如从 "D:/.../Debug/29A1_PM.hex" 提取 "D:/.../Debug/"
    // 3. 确保路径格式正确（Windows下处理反斜杠）
    dirPath = QDir::toNativeSeparators(dirPath);

    QString sourcePath = dirPath + "\\29A1_ULP.hex";
    QString destPath = OutputPath + "29A1_ULP.hex";
    // 1. 检查源文件是否存在
    if (!QFile::exists(sourcePath))
    {
        qDebug() << "源文件不存在！";
        return;
    }

    // 2. 如果目标文件已存在，可以选择删除它（覆盖模式）
    if (QFile::exists(destPath))
    {
        QFile::remove(destPath); // 删除旧文件
        qDebug() << "已删除旧文件，准备覆盖...";
    }
    // 3. 执行拷贝
    if (QFile::copy(sourcePath, destPath))
    {
        qDebug() << "拷贝成功！";
    }
    else
    {
        qDebug() << "拷贝失败！";
    }

    //打开文件夹
    // 1. 定义文件夹路径
    QString folderPath = OutputPath;

    // 2. 将路径转换为 URL (本地文件路径必须使用 fromLocalFile)
    QUrl url = QUrl::fromLocalFile(folderPath);

    // 3. 打开
    bool success = QDesktopServices::openUrl(url);

    if (!success)
    {
            qDebug() << "打开文件夹失败：" << folderPath;
    }
    ExternTool externtool;
    externtool.mrk3LinkExternalTool();
}

void TestFileWidget::on_btn_split1200_clicked()
{
    QString filePath = lEdit_FilePath->text();
    if(filePath.isEmpty() || !filePath.contains(".map"))
    {
        emit DebugPrintf("未选择文件或者文件类型不是.map");
        return;
    }
    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly))
    {
        qDebug() << "无法打开文件";
        return;
    }
    QTextStream in(&file);
    in.setCodec("UTF-8"); // 根据实际文件编码调整，如 "GBK" 或 "System"

    int totalStackFrameLines = 0;
    QList<QString> matchedLines;
    QList<long long> StartAlladdrs;
    QList<long long> EndAlladdrs;
    // 匹配包含 "stack frame size = ..." 的行，并捕获数字
    QRegularExpression stackRegex("stack frame size\\s*=\\s*(\\d+)");

    // 匹配指令行 "0x00000000 < 0x1200>" 或 "0x00000000 < 0×1200>" (兼容乘号)
    // (0x[0-9a-fA-F]+) : 捕获第一个以 0x 开头的十六进制数字
    QRegularExpression addrRegex("0x([0-9a-fA-F]+)\\.\\.0x([0-9a-fA-F]+)");//("^\\s*(0x[0-9a-fA-F]+)");
    // 阈值: 0x1200
    const long long MAX_ADDRESS = 0x1200;

    while (!in.atEnd())
    {
        QString line = in.readLine();

        // 1. 判断是否包含 "stack frame size"（忽略大小写）
        if (line.contains("stack frame size", Qt::CaseInsensitive))
        {
                totalStackFrameLines++;

                // 2. 提取等号后的数值
                QRegularExpressionMatch match = stackRegex.match(line);
                if (match.hasMatch())
                {
                    QRegularExpressionMatch match1 = addrRegex.match(line);
                    if(match1.hasMatch())
                    {
                        QString addrStr = match1.captured(1); // 获取捕获到的地址字符串，如 "0x0000025f"
                        QString EndaddrStr = match1.captured(2);
                        bool ok;

                        // 2. 转换为长整型 (16进制)
                        long long address = addrStr.toLongLong(&ok, 16);
                        long long Eaddress = EndaddrStr.toLongLong(&ok, 16);

                        // 3. 检查转换是否成功，且地址小于 0x1200
                        if (ok && address < MAX_ADDRESS)
                        {
                            matchedLines.append(line);
                            StartAlladdrs.append(address);
                            EndAlladdrs.append(Eaddress);
                        }

                    }
                }
            }
        }

        file.close();
//        for(int i = 0; i < matchedLines.length(); i++)
//        {
//            qDebug() << matchedLines.at(i);
//        }

        QRegularExpression Rightreg("\\vector_table\\b|\\bphcaiKEyLLGenFunc_CS\\b|\\bhwsetup\\b|\\bmain\\b|\\bphcaiKEyLLGenFunc_Timer\\b|\\bphcaiKEyLLGenFunc_ULPEE\\b|\\bphcaiKEyLLGenFunc_HITAG\\b|\\bphcaiKEyLLGenFunc_IIU\\b");

        QStringList filteredLines;
        QList<long long> Taddrs;
        QList<long long> TEaddrs;
        uint16_t index = 0;
        for (const QString &line : matchedLines) {
            QRegularExpressionMatch match = Rightreg.match(line);
            if (match.hasMatch()) {
                filteredLines.append(line);           // 收集整行

                Taddrs.append(StartAlladdrs.at(index));


                QRegularExpression wordRegex("\\((\\d+)\\s+word\\(s\\)\\s+removed\\)");

                QRegularExpressionMatch match3 = wordRegex.match(line);
                if (match.hasMatch())
                {
                    bool ok;
                    long long pos = match3.captured(1).toLongLong(&ok, 16);
                    long long Eaddr = EndAlladdrs.at(index) + pos;
                    TEaddrs.append(Eaddr);
                }
                else
                {
                    TEaddrs.append(EndAlladdrs.at(index));
                }
            }
            index++;
        }
        for(uint16_t i = 1; i < Taddrs.size(); i++)
        {
//            qDebug() << QString("0x%1 - 0x%2").arg(Taddrs.at(i), 4, 16, QLatin1Char('0')).arg(TEaddrs.at(i), 4, 16, QLatin1Char('0'));
            if((TEaddrs.at(i - 1) + 1) != Taddrs.at(i))
            {
                emit DebugPrintf(QString("_reserved PM 0x%1..0x%2").arg(TEaddrs.at(i - 1) + 1, 4, 16, QLatin1Char('0')).arg(Taddrs.at(i) - 1, 4, 16, QLatin1Char('0')));
            }
        }
        emit DebugPrintf(QString("_reserved PM 0x%1..0x11FF").arg(TEaddrs.last() + 1, 4, 16, QLatin1Char('0')));
}
QString TestFileWidget::selectHexFile()
{
    QString fileName;
    QString filter = "Hex文件 (*.hex);";  // 设置文件过滤器，支持.bin文件和所有文件
    if(lineEdit_OpenErom->text() != "")
    {
        fileName = QFileDialog::getOpenFileName(nullptr, "打开BootHex文件", lineEdit_OpenErom->text(), filter);
    }
    else if(lineEdit_RO->text() != "")
    {
        fileName = QFileDialog::getOpenFileName(nullptr, "打开BootHex文件", lineEdit_RO->text(), filter);
    }
    else
    {
        fileName = QFileDialog::getOpenFileName(nullptr, "打开BootHex文件", "D:\\chenrufu_manger\\SVN_K2\\crk_2\\", filter);
    }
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

//合并逻辑
void TestFileWidget::mergeHexFiles(const QString &baseFile, const QString &EromFile, const QString &ROFile,const QString &output)
{
    //1.解析地址及其数据
    QMap<quint32, QString> BootMap = parseHexFile(baseFile,0);
    QMap<quint32, QString> EromMap = parseHexFile(EromFile,1);
    QMap<quint32, QString> ROMap = parseHexFile(ROFile,2);

    //2.写入数据
    // 获取当前时间并格式化
//    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmm");
//    QFile outputFile(output + "output_" + timestamp +".hex");
    QFile outputFile(output + "output_29A1_EROM.hex");
    if(outputFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&outputFile);

        //2.1处理boot部分
        for(auto it = BootMap.begin(); it != BootMap.end(); ++it)
        {
            out << it.value() << "\n";
        }

        //2.2处理erom部分
        for(auto it = EromMap.begin(); it != EromMap.end(); ++it)
        {
            qDebug() << ROMap.begin().key();
//            if(it.key() >= ROMap.begin().key())
//            {
//                break;
//            }
            out << it.value() << "\n";
        }

        //2.3处理ro部分
        for(auto it = ROMap.begin(); it != ROMap.end(); ++it)
        {
            out << it.value() << "\n";
        }
        // 写入结束符
        out << ":00000001FF\n";
        outputFile.close();
        emit DebugPrintf("Merge Success!");

    }
}

QMap<quint32, QString> TestFileWidget::parseHexFile(const QString &filePath,const quint8 type)
{
    QMap<quint32, QString> memoryMap;
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        emit DebugPrintf(QString("Cannot open file:%1").arg(filePath));
        return memoryMap;
    }
    QTextStream in(&file);

    while (!in.atEnd())
    {
        QString line = in.readLine();
        if(!line.startsWith(":"))
        {
            continue;
        }
        //Boot解析
        if(type == 0)
        {
            quint32 addr = line.mid(3,4).toULong(nullptr,16);//提取地址
//            qDebug() << "uboot addr: " << addr;
            if(addr < 0x2400)
            {
                memoryMap.insert(addr,line);
            }
            else
            {
                break;
            }
        }
        //Erom解析
        else if(type ==1)
        {
            quint32 addr = line.mid(3,4).toULong(nullptr,16);//提取地址
//            qDebug() << "erom addr: " << addr;
            if(addr >= 0x2400)
            {
                memoryMap.insert(addr,line);
            }
        }
        //Erom
        else
        {
            quint32 addr = line.mid(3,4).toULong(nullptr,16);//提取地址
//            qDebug() << "ro addr: " << addr;
            if(addr >= 0x2400)
            {
                memoryMap.insert(addr,line);
            }
        }
    }
    return memoryMap;
}


QString TestFileWidget::insertAddFun(const QString &code)
{
    QString result;
    QTextStream stream(&result);
    QTextStream in(const_cast<QString*>(&code));

    QString line;
    uint16_t Count = 0x00;
    while(!in.atEnd())
    {
        line = in.readLine();

        //判断当前行是否是函数定义的开始
        if(isPotentialFunctionDefinition(line))
        {
            //读取后续行，直到找到{
            QString funcDef = line;//保存这个函数的字符串
            int braceCount = 0;
            bool foundOpenBrace = false;
            QString followingLines;

            //检查当前行是否已包含'{'
            if(line.contains('{'))
            {
                foundOpenBrace = true;
                //统计当前行的{和}
                braceCount +=line.count('{') - line.count('}');
            }

            //如果还没找到{,继续读下一行
            while(!foundOpenBrace && !in.atEnd())
            {
                QString nextLine = in.readLine();
                funcDef += "\n" +nextLine;
                followingLines += nextLine + "\n";

                if(nextLine.contains('{'))
                {
                    foundOpenBrace = true;
                    braceCount +=line.count('{') - line.count('}');
                }
            }

            //如果找到{,且不是结构体，枚举，函数指针中
            if(foundOpenBrace && !isInsideStructOrArray(funcDef))
            {
                //找到函数体开始{位置在funcDef中
                int bracePos = funcDef.indexOf('{');
                //插入add_fun,在{之后，下一行之前
                QString beforeBrace = funcDef.left(bracePos + 1);//包含{
                QString afterBrace = funcDef.mid(bracePos + 1).trimmed();

                //构建新函数体
                QString newFuncBody;
                QString AddFunName = QString("\n\tphcaiKEyLLGenFunc_Util_MDI_SendUserData(%1);\n").arg(Count);
                Count++;
                if(afterBrace.startsWith("\n") || afterBrace.isEmpty())
                {
                    newFuncBody = beforeBrace + AddFunName + afterBrace;
                }
                else
                {
                    newFuncBody = beforeBrace + AddFunName + afterBrace;
                }
                stream << newFuncBody;
            }
            else
            {
                //不是函数原样输出
                stream << funcDef;
            }
        }
        else
        {
            stream << line << "\n";
        }
    }
    return result;
}

bool TestFileWidget::isPotentialFunctionDefinition(const QString &line)
{
    //去除注释何多余空格
    QString clean = line;
//删除从//开始到行尾的所有内容
    clean.remove(QRegularExpression("//.*"));


// /\\* ->处理/\* ->正则解释为 /*   删除/* xxxxx  */
    clean.remove(QRegularExpression("/\\*.*?\\*/"));
    clean = clean.trimmed();

    if(clean.isEmpty() || clean.startsWith("#") || clean.startsWith("//") || clean.startsWith("/*") || clean.endsWith(";"))
    {
        return false;
    }

    //必须包含'(' 和 ')',且'('在')'之前
    int parenOpen = clean.indexOf('(');
    int parenClose = clean.indexOf(')');
    if(parenOpen == -1 || parenClose == -1 || parenOpen > parenClose)
    {
        return false;
    }
    //函数名通常在"("前,且是标识符
    QString beforeParent = clean.left(parenOpen).trimmed();
    if(beforeParent.isEmpty())
        return false;

    //函数是否以常见的关键字开头
    static const QStringList keywords = {
        "if", "for", "while", "switch", "sizeof", "return", "case", "else"
    };

/*
 * "\\bsizeof\\s*\\("
 *  \\b为(单词边界)，有效匹配sizeof(int),无效匹配mysizeof(...)
 * sizeof字面量，直接匹配的字符串
 * \\s* -->\s*(零个或多个空白字符空格，table,换行)
 * \\( -> \(:字面量左符号
*/
    for(const QString &kw : keywords)
    {
        if(clean.startsWith(kw + "(") || QRegularExpression("\\b" + kw + "\\s*\\(").match(clean).hasMatch())
            return false;
    }

    //最后一个词应该为函数名(标识符)
    QStringList tokens = beforeParent.split(QRegularExpression("\\s+"),Qt::SkipEmptyParts);
    if(tokens.isEmpty())
        return false;
/*
 * ^[a-zA-Z_][a-zA-Z0-9_]*$
 * ^:行首瞄点：匹配字符串的开始位置
 * [a-zA-Z_]第一个字符必须是:英文字母(大小写)或下划线_
 * [a-zA-Z0-9_]*:后续字符可以是字母，数字，下划线重复0次或多次
 * $:行尾瞄点:匹配字符串的结束位置
*/
    QString lastToken = tokens.last();
    QRegularExpression identRx("^[a-zA-Z_][a-zA-Z0-9_]*$");
    if(!identRx.match(lastToken).hasMatch())
        return false;

    qDebug() << lastToken;
    return true;
}

bool TestFileWidget::isInsideStructOrArray(const QString &funcDef)
{
    QString lower = funcDef.toLower();

    //如果包含 struct/union/typedef 且{在关键词之后，可能是结构体
    if((lower.contains("struct") || lower.contains("union") || lower.contains("typedef")) &&
            (lower.indexOf('{') > lower.indexOf("struct") ||
             lower.indexOf('{') > lower.indexOf("union") ||
             lower.indexOf('{') > lower.indexOf("typedef")))
    {
        return true;
    }
    //检查是否为函数指针数组：如void (*f[])()
    if(funcDef.contains(QRegularExpression(R"(\*\s*\w+\s*\[)")))
    {
        return true;
    }

    //检查是否赋值初始化:如 = {...}
    if(funcDef.contains('='))
    {
        int eqPos = funcDef.indexOf('=');
        int bracePos = funcDef.indexOf('{');
        if(bracePos != -1 && bracePos > eqPos)
        {
            return true;
        }
    }
    return false;
}
