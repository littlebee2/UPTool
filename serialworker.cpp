#include "serialworker.h"
#include <QDebug>
#include <QRegularExpression>
#include "QFileDialog"
uint8_t registerBuff[22] = {0};
SerialWorker::SerialWorker(QObject *parent):QObject(parent)
{
    serial = nullptr;
    //创建定时器
    timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,&SerialWorker::Timer_Elapsed);
    serialValInit();
    timer->start(10);
    //更新解析数据定时器
    QTimer *updateDebugTimer = new QTimer(this);
    connect(updateDebugTimer,&QTimer::timeout,[=]
    {
        QMutexLocker locker(&debugMutex);

        if(!debugBuffer.isEmpty())
        {
            emit debugPrintf(debugBuffer.join("\n"));
            debugBuffer.clear();
        }
    });
    updateDebugTimer->start(100);
    OnlyShowAscii = false;
    NoHFlag = false;
    NoLFlag = false;
}

SerialWorker::~SerialWorker()
{
    if(serial)
    {
        if(serial->isOpen())
        {
            serial->close();
        }
        delete serial;
    }
    timer->stop();
    delete timer;
}

//启动串口，Q_INVOKEABLE使其可被跨线程调用
void SerialWorker::startSerialPort(const QString &portName,const int buadRate,
                                   const QString checkStr,const int dataBit, const int stopBit)
{
    Q_UNUSED(dataBit);
    Q_UNUSED(checkStr);
    Q_UNUSED(stopBit);
    if(!serial)
    {
        serial = new QSerialPort();//创建串口对象
    }

    serial->setPortName(portName);//设置端口名
    serial->setBaudRate(buadRate);//设置波特率
//    serial->setDataBits(static_cast<DataBits>(dataBit));
//    serial->setStopBits(stopBit);

    //连接串口readyread信号到handlerReadyRead槽函数
    connect(serial,&QSerialPort::readyRead,this,&SerialWorker::handlerReadyRead);

    //使用读写模式打开串口
    if(serial->open(QIODevice::ReadWrite))
    {
        QString temp = "%1成功被打开";
        qDebug() << temp.arg(portName);
        emit serialStatu(true);
    }
    else
    {
        emit serialStatu(false);
        emit errorOccurred(serial->errorString());
    }
}

//停止串口操作
void SerialWorker::stopSerialPort()
{
    if(serial && serial->isOpen())
    {
        serial->close();
        qDebug() << "串口已关闭";
        emit serialStatu(false);
    }
}

//写入数据到串口
void SerialWorker::handlerWriteData( const QByteArray &data)
{
    if(serial && serial->isOpen())
    {
        Send_DataPacket(data,true);
    }
    else
    {
         emit errorOccurred("串口未打开");
    }
}

void SerialWorker::changeRecvMode(bool arg)
{
    OnlyShowAscii = arg;
}

void SerialWorker::changeHFshowMode(bool arg)
{
    NoHFlag = arg;
}

void SerialWorker::changeLFshowMode(bool arg)
{
    NoLFlag = arg;
}

//处理串口接收函数
void SerialWorker::handlerReadyRead()
{
    QByteArray data = serial->readAll();
    if(OnlyShowAscii == true)
    {
        QString asciiSrt = QString::fromStdString(data.toStdString());
        OnlyShowAsciistruct.timeout = 5;
        OnlyShowAsciistruct.buf += asciiSrt;
//        emit debugPrintf(asciiSrt);
    }
    else
    {
        uint32_t rxlen = static_cast<uint32_t>(data.size());
        for(uint32_t i = 0; i < rxlen; i++)
        {
            serialVar.rxBuf[serialVar.rxHead++] = static_cast<uint8_t>(data.at(i));
            serialVar.rxHead %= SERIAL_RX_BUF_SIZE;
        }
        serialVar.len +=rxlen;
        serialVar.timeOut = 100;
        //
        QString hexString;
        for (int i =0 ; i < data.size() ;++i)
        {
            hexString.append(QString::number(static_cast<unsigned char>(data.at(i)),16).toUpper()
                          .rightJustified(2,'0')+' ');
        }
        if(!hexString.isEmpty())
        {
            hexString.chop(1);
        }
        emit dataReceived(hexString);
    }
}


void SerialWorker::Timer_Elapsed()
{
    if(serialVar.len)
    {
        /*1.接收到的是A5的帧头*/
        if(serialVar.rxBuf[serialVar.rxTail] == COMMUNICATE_RX_HEAD)
        {
            /*2.长度大于最小长度*/
            if(serialVar.len >= COMMUNICAT_MIN_SIZE)
            {
                /*3.实际帧长度大于当前接收到的函数*/
                uint8_t Reallen = serialVar.rxBuf[(serialVar.rxTail+1)%SERIAL_RX_BUF_SIZE];

//                uint8_t len_H = serialVar.rxBuf[(serialVar.rxTail+1)%SERIAL_RX_BUF_SIZE];
//                uint8_t len_L = serialVar.rxBuf[(serialVar.rxTail+2)%SERIAL_RX_BUF_SIZE];
//                uint16_t Reallen_16 = static_cast<uint16_t>(len_H << 8 |len_L);
//                qDebug() << QString("len:%1").arg(Reallen_16);
//                if(serialVar.len >= Reallen_16)
//                {
//                    QByteArray dat;
//                    for(uint16_t i= 0; i < Reallen_16; i++)
//                    {
//                        dat.append(serialVar.rxBuf[(serialVar.rxTail + i)%SERIAL_RX_BUF_SIZE]);
//                    }
//                    /*4.crc校验*/
//                    uint8_t crc = calculateXOR(dat,dat.size()-1);
//                    if(crc == static_cast<uint8_t>(dat.back()))
//                    {
//                        /*5.数据处理函数*/
//                        //qDebug() << QString("crc: %1 校验成功").arg(crc,2,16,QLatin1Char('0'));
//                        //提取第三到倒数第二个数据
//                        uint8_t len = dat.size() - 4;
//                        QByteArray subBytes = dat.mid(3,len);
//                        dataProcess(subBytes);
//                        /*6.删除制定字节数*/
//                        serialVar.rxTail = (serialVar.rxTail + Reallen_16) % SERIAL_RX_BUF_SIZE;
//                        serialVar.len -= Reallen_16;
//                    }
//                    else
//                    {
//                        qDebug() << QString("crc failed calcrc:%1 crc:%2").arg(crc).arg(static_cast<uint8_t>(dat.back()));
//                        serialVar.rxTail = (serialVar.rxTail + 1) % SERIAL_RX_BUF_SIZE;
//                        serialVar.len--;
//                    }
//                }
                if(serialVar.len >= Reallen)
                {
                    QByteArray dat;
                    for(uint8_t i= 0; i < Reallen; i++)
                    {
                        dat.append(serialVar.rxBuf[(serialVar.rxTail + i)%SERIAL_RX_BUF_SIZE]);
                    }
                    /*4.crc校验*/
                    uint8_t crc = calculateXOR(dat,dat.size()-1);
                    if(crc == static_cast<uint8_t>(dat.back()) || 0xA5 == static_cast<uint8_t>(dat.at(5)))
                    {
                        /*5.数据处理函数*/
                        //qDebug() << QString("crc: %1 校验成功").arg(crc,2,16,QLatin1Char('0'));
                        //提取第三到倒数第二个数据
                        uint8_t len = dat.size() - 3;
                        QByteArray subBytes = dat.mid(2,len);
                        dataProcess(subBytes);
                        /*6.删除制定字节数*/
                        serialVar.rxTail = (serialVar.rxTail + Reallen) % SERIAL_RX_BUF_SIZE;
                        serialVar.len -= Reallen;
                    }
                    else
                    {
                        qDebug() << QString("crc failed calcrc:%1 crc:%2").arg(crc).arg(static_cast<uint8_t>(dat.back()));
                        serialVar.rxTail = (serialVar.rxTail + 1) % SERIAL_RX_BUF_SIZE;
                        serialVar.len--;
                    }
                }
            }
        }
        else
        {
            serialVar.rxTail = (serialVar.rxTail + 1) % SERIAL_RX_BUF_SIZE;
            serialVar.len--;
        }
    }
    if(serialVar.timeOut)
    {
        serialVar.timeOut--;
        if(!serialVar.timeOut && serialVar.len)
        {
            qDebug() << QString("timeout：clear %1 bytes data").arg(serialVar.len);
            serialVar.len = 0;
            serialVar.rxHead = serialVar.rxTail = 0;
        }
    }

//处理assic数据
    if(OnlyShowAsciistruct.timeout)
    {
        OnlyShowAsciistruct.timeout--;
        if(!OnlyShowAsciistruct.timeout)
        {
           QString header = "Hex Data (16 bytes): ";
           if(OnlyShowAsciistruct.buf.contains(header))
           {
//               emit debugPrintf(OnlyShowAsciistruct.buf);
               int headerPos = OnlyShowAsciistruct.buf.indexOf(header);
               QString hexString = OnlyShowAsciistruct.buf.mid(headerPos + header.length());

                // 4. 将字符串转换为 QByteArray (fromHex 会自动忽略空格)
               QByteArray bytes = QByteArray::fromHex(hexString.toLatin1());
               const struct RssiFrame *frame = reinterpret_cast<const struct RssiFrame*>(bytes.constData());

                   // 3. 发射信号
                   emit debugPrintf(
                       QString("N:%1; CH1: %2 %3; CH2: %4 %5; CH3: %6 %7;")
                       .arg(frame->Norse)
                       .arg(frame->CH1_Range)
                       .arg(frame->CH1_Val)
                       .arg(frame->CH2_Range)
                       .arg(frame->CH2_Val)
                       .arg(frame->CH3_Range)
                       .arg(frame->CH3_Val)
                   );
               emit SendMsgRssi2(frame->Norse,frame->CH1_Range,frame->CH1_Val,frame->CH2_Range,frame->CH2_Val,frame->CH3_Range,frame->CH3_Val,frame->Vag);
           }
           else
           {
               emit debugPrintf(OnlyShowAsciistruct.buf);
           }
           OnlyShowAsciistruct.buf.clear();
        }
    }
    if(updateVar.step == UPDATE_STEP_DFU_UPDATE && updateVar.count != 0)
    {
        if(updateVar.count >= 0xA)
        {
            updateVar.count = 0;
            updateVar.step = UPDATE_STEP_START;
        }
        else
        {
            Auto_Update();
        }
    }
}

void SerialWorker::serialValInit()
{
    serialVar.len = 0;
    serialVar.timeOut = 0;
    serialVar.rxHead = serialVar.rxTail = 0;
}

uint8_t SerialWorker::calculateXOR(QByteArray &dat, uint16_t len)
{
    uint8_t result = 0;
    for(uint16_t i = 0; i < len; i++)
    {
        result ^= static_cast<uint8_t>(dat.at(i));
    }
    return result;
}

void SerialWorker::dataProcess(QByteArray &dat)
{
    uint8_t len = dat.size() - 1;
    QByteArray subBytes = dat.mid(1,len);
    uint8_t Rowcode = dat[0];
    dat[0] = dat[0] & 0x7f;
    switch(dat[0])
    {
        case EVETN_CODE_KEYCODE:
            keyCodeProcess(subBytes);
        break;

        case EVENT_CODE_LF:
            LfCodeProcess(subBytes);
        break;
        case EVENT_CODE_DFU:
            fireware_DataProcess(Rowcode,subBytes);
        break;
    }
}

void SerialWorker::keyCodeProcess(QByteArray &dat)
{
    QMutexLocker locker(&debugMutex);
    QString str;
    switch (static_cast<uint8_t>(dat.at(0)))
    {
        case CMD_KEYCODE_CONFIG://配置
        {
            if(!dat[1])
                str +="切换钥匙成功";
            else
                str +="数据长度不对，不是0x66,切换钥匙失败";
        }
        break;

        case CMD_KEYCODE_QUERY://查询
        {
            if(static_cast<uint8_t>(dat.at(1)) < ProjectVal.length())
            {
                if(static_cast<uint8_t>(dat.at(2)) == false)
                {
                    str += "获取到的钥匙工程号: " + ProjectVal[dat[1]];
                }
                else
                {
                    str += "正在测试钥匙工程号: " + ProjectVal[dat[1]] + "的PKE";
                }
            }
            else
            {
                str += "获取到未知钥匙工程号";
            }
        }
        break;
        case CMD_KEYCODE_REPORT:
        {
            if(NoHFlag == false)
            {
                str +="KEY_DATA: ";
                uint8_t len = dat.size();  // 假设从索引1到倒数第二个字节是正确的范围
                for(uint8_t i = 1; i < len; i++)
                {
                    str.append(QString::number(static_cast<unsigned char>(dat.at(i)),16).toUpper()
                               .rightJustified(2, '0')+' ');
                }
                if(len == 13)
                {
                    emit SendMsgRssi(dat.mid(1));
                }
            }
        }
        break;

        case CMD_KEYCODE_PKETEST:
            if(static_cast<uint8_t>(dat.at(1)) == 0)
            {
                str += "配置PKE测试成功";
            }
            else
            {
                str += "配置PKE测试失败，数据长度不对";
            }
        break;

        case CMD_KEYCODE_ERROR:
        {
            if(NoHFlag == false)
            {
                if(dat.size() >= 3)
                {
                    if(static_cast<uint8_t>(dat[1]) == 0x01)
                    {
                       str.append(QString("错误:钥匙数据步骤解码错误: %1").arg(static_cast<uint8_t>(dat[2])));
                    }
                }
            }
        }
        break;
    }
    if(!str.isEmpty())
    {
        debugBuffer.append(str);
    }
}

void SerialWorker::LfCodeProcess(QByteArray &dat)
{
    QMutexLocker locker(&debugMutex);
    QString str;
    switch (static_cast<uint8_t>(dat.at(0)))
    {
        case CMD_LF_REPORT:
            if(NoLFlag == false)
            {
                str += QString("LF_RECV_BITS: %1 :").arg(static_cast<uint8_t>(dat.at(1)));
                uint8_t len = dat.size();  // 假设从索引1到倒数第二个字节是正确的范围
                for(uint8_t i = 2; i < len; i++)
                {
                    str.append(QString::number(static_cast<unsigned char>(dat.at(i)),16).toUpper()
                               .rightJustified(2, '0')+' ');
                }
            }
        break;
        case CMD_LF_CONFIG:
              if(static_cast<uint8_t>(dat.at(1)) == 0)
              {
                  str += QString("配置完成");
              }
              else
              {
                   str += "配置寄存器长度错误";
              }
        break;

        case CMD_LF_COMMAND:
            if(static_cast<uint8_t>(dat.at(1)) == 0)
            {
                str += QString("命令配置成功");
            }
            else if(static_cast<uint8_t>(dat.at(1)) == 1)
            {
                 str += "未知命令";
            }
            else
            {
                str += "长度错误";
            }
        break;

        case CMD_LF_READRIGSTER:
            if(static_cast<uint8_t>(dat.at(1)) != 0xff)
            {
               registerBuff[static_cast<uint8_t>(dat.at(1))] = static_cast<uint8_t>(dat.at(2));
               str += QString("读取LF寄存器%1: 0x%2").arg(static_cast<uint8_t>(dat.at(1))).arg(static_cast<uint8_t>(dat.at(2)),2,16,QChar('0'));
            }
            else
            {
                 str += "长度错误";
            }
        break;

        case CMD_LF_OPENORCLOSE:
            if(static_cast<uint8_t>(dat.at(1)) != 0xff)
            {
              if(NoLFlag == false)
                  str +="已开启处理LF数据";
              else
                  str +="已关闭处理LF数据";
            }
            else
            {
                 str += "长度错误";
            }
        break;
    }
    if(!str.isEmpty())
    {
        debugBuffer.append(str);
    }
}

void SerialWorker::Send_DataPacket(const QByteArray &dat, bool ack)
{
    Q_UNUSED(ack);
    QByteArray buf;
    buf.append(static_cast<uint8_t>(COMMUNICATE_TX_HEAD)); //0x5A
    uint16_t len = dat.size() + 4;
    uint8_t len_H = static_cast<uint8_t>((len >> 8) & 0xFF);
    uint8_t len_L = static_cast<uint8_t>(len & 0xFF);
    buf.append(static_cast<uint16_t>(len_H));
    buf.append(static_cast<uint16_t>(len_L));
    for(uint16_t i = 0; i < dat.size(); i++)
    {
        buf.append(dat.at(i));
    }
    uint8_t crc = calculateXOR(buf,buf.size());
    buf.append(static_cast<uint8_t>(crc));
    /*超时机制，暂时不写*/
//    emit writeData(buf);
//    QString hexString;
//    for (int i =0 ; i < buf.size() ;++i)
//    {
//        hexString.append(QString::number(static_cast<unsigned char>(buf.at(i)),16).toUpper()
//                      .rightJustified(2,'0')+' ');
//    }
//    if(!hexString.isEmpty())
//    {
//        hexString.chop(1);
//    }
//    emit writeData(hexString);
    serial->write(buf);
}
/***********************************************************/
void SerialWorker::fireware_DataProcess(uint8_t Code,QByteArray &dat)
{
    QString str;
    switch(dat.at(0))
    {
        case DFU_QUERY:
        if(dat.at(1) == 4)
        {
            // 格式化版本号
            QString ver = QString("V%1.%2")
                              .arg(dat.at(2), 2, 16, QChar('0')) // 使用2位宽度，16进制，前导零
                              .arg(dat.at(3), 2, 16, QChar('0')); // 使用2位宽度，16进制，前导零

            str += "CRC："+ ver;
            QByteArray Msg;
            Msg.append(static_cast<uint8_t>(DFU_QUERY));
            Msg.append(dat.at(2));
            Msg.append(dat.at(3));
            emit firewareMsg(Msg);
        }
        break;

        case DFU_ENTER:
            if(dat.at(1) == 1 && UPDATE_STEP_DFU_UPDATE == updateVar.step)
            {
                str += "进入升级模式...";
                updateVar.count = 0;
                updateVar.step = UPDATE_STEP_FLASH_ERASY;
                Flash_Erasy((uint32_t)updateVar.size);
            }
        break;

        case DFU_ERASY:
            if((Code & 0x80) == 0)
            {
                if (dat.at(1) == 0 && UPDATE_STEP_FLASH_ERASY == updateVar.step)
                {
                    str += "Flash 擦除成功,开始升级....";
                    updateVar.step = UPDATE_STEP_DATA_PROGRAM;
                    updateVar.nowPacket = 1;
                    QByteArray dat;
                    dat.append(EVENT_CODE_DFU);
                    dat.append(DFU_DATA);
                    dat.append(updateVar.nowPacket >> 8 & 0xFF);
                    dat.append(updateVar.nowPacket & 0xFF);
                    dat.append(static_cast<uint8_t>(DFU_SINGLE_PACKET_SIZE));
                    for(int i=0; i<DFU_SINGLE_PACKET_SIZE;i++)
                        dat.append(updateVar.dat[i]);
                    emit ProgressBar_value(updateVar.nowPacket);
                    //handlerWriteData(dat);
                    QMetaObject::invokeMethod(this,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
                }
                else
                {
                    str += QString("Flash 擦除失败，错误码：%1").arg(dat.at(2));
                    QByteArray Msg;
                    Msg.append(static_cast<uint8_t>(DFU_EXIT));
                    emit firewareMsg(Msg);
                }
            }
            else
            {
                str += "Flash擦除中...";
            }
        break;
        case DFU_DATA:
            if(Code & 0x80)
                return;
//            uint16_t packet = static_cast<uint16_t>(dat.at(1) << 8) | static_cast<uint8_t>(dat.at(2));
            // 假设数据是小端序 (Little-Endian): dat[0]是低位, dat[1]是高位
            uint16_t packet = (static_cast<uint16_t>(static_cast<uint8_t>(dat.at(1))) << 8) | static_cast<uint16_t>(static_cast<uint8_t>(dat.at(2)));
             qDebug() << packet;
            if (dat.at(3) == 0 && UPDATE_STEP_DATA_PROGRAM == updateVar.step)
            {
                if (packet > updateVar.totalPacket)
                {
                    qDebug() << updateVar.totalPacket;
                    //MessageBox.Show("升级包错误！", "错误", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    str += QString("升级数据包错误！:0x%1").arg(packet,4,16,QChar('0')).toUpper();
                    QByteArray Msg;
                    Msg.append(static_cast<uint8_t>(DFU_EXIT));
                    emit firewareMsg(Msg);
                }
                else if (packet != updateVar.totalPacket)
                {
                    emit ProgressBar_value(updateVar.nowPacket);
                    updateVar.nowPacket = packet + 1;
                    uint8_t len;
                    if (updateVar.nowPacket != updateVar.totalPacket)
                        len = DFU_SINGLE_PACKET_SIZE;
                    else
                        len = (uint8_t)(updateVar.size - (updateVar.nowPacket - 1) * DFU_SINGLE_PACKET_SIZE);
                    QByteArray dat;
                    dat.append(EVENT_CODE_DFU);
                    dat.append(DFU_DATA);
                    dat.append(updateVar.nowPacket >> 8 & 0xFF);
                    dat.append(updateVar.nowPacket & 0xFF);
                    dat.append(len);
                    for(int i=0; i<len;i++)
                        dat.append(updateVar.dat[(updateVar.nowPacket - 1) * DFU_SINGLE_PACKET_SIZE + i]);
                    //handlerWriteData(dat);
                    QMetaObject::invokeMethod(this,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));

                    if((packet + 1) == updateVar.totalPacket)
                    {
                        emit ProgressBar_value(updateVar.totalPacket);
                        QByteArray Msg;
                        Msg.append(static_cast<uint8_t>(DFU_EXIT));
                        emit firewareMsg(Msg);
                        str += "升级成功!";
                    }
                }
                else
                {
                    emit ProgressBar_value(updateVar.totalPacket);
                    QByteArray Msg;
                    Msg.append(static_cast<uint8_t>(DFU_EXIT));
                    emit firewareMsg(Msg);
                    str += "升级成功!";
                }
            }
            else
            {
                str += QString("数据写入失败！错误码：%1").arg(dat.at(4));
            }
        break;
    }
    if(!str.isEmpty())
    {
        debugBuffer.append(str);
    }
}

void SerialWorker::Auto_Update()
{
    QByteArray dat;
    dat.append(static_cast<uint8_t>(EVENT_CODE_DFU));
    dat.append(static_cast<uint8_t>(DFU_ENTER));
    handlerWriteData(dat);
    QMetaObject::invokeMethod(this,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
}

void SerialWorker::Flash_Erasy(uint32_t size)
{
    QByteArray dat;
    dat.append(static_cast<uint8_t>(EVENT_CODE_DFU));
    dat.append(static_cast<uint8_t>(DFU_ERASY));
    dat.append(static_cast<uint8_t>(size >> 24 & 0xFF));
    dat.append(static_cast<uint8_t>(size >> 16 & 0xFF));
    dat.append(static_cast<uint8_t>(size >> 8 & 0xFF));
    dat.append(static_cast<uint8_t>(size & 0xFF));
    dat.append(static_cast<uint8_t>(DFU_SINGLE_PACKET_SIZE));
    //handlerWriteData(dat);
    QMetaObject::invokeMethod(this,"handlerWriteData",Qt::QueuedConnection,Q_ARG(QByteArray,dat));
}

bool SerialWorker::Open_File(QString path)
{
    try
    {
        QFile fs(path);
        if (fs.open(QIODevice::ReadOnly))
        {
            updateVar.step = UPDATE_STEP_DFU_UPDATE;
            updateVar.dat = fs.readAll();
            updateVar.size = static_cast<uint32_t>(fs.size());
            updateVar.totalPacket = (updateVar.size + DFU_SINGLE_PACKET_SIZE - 1) / DFU_SINGLE_PACKET_SIZE;
            updateVar.nowPacket = 1;
            QString formatString = "升级文件大小：%1 Byte; 总包数: %2"; // 使用%1作为占位符
            QString resultString = formatString.arg(updateVar.size).arg(updateVar.totalPacket); // 使用arg方法替换占位符
            emit debugPrintf(resultString);
            emit ProgressBar_Range(static_cast<int>(updateVar.totalPacket));
        }
    }
    catch (...)
    {
        return false;
    }
    return true;
}


void SerialWorker::updateslot(QString filePath)
{
    if(Open_File(filePath))
    {
        updateVar.count = 1;
        Auto_Update();
    }
    else
    {
        emit debugPrintf("打开文件升级失败");
    }
}

void SerialWorker::InitProjectMsg(const QStringList &data)
{
    ProjectVal = data;
//    qDebug() << ProjectVal;
}
