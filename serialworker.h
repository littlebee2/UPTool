#ifndef SERIALWORKER_H
#define SERIALWORKER_H

#include <QObject>
#include <QSerialPort>
#include <QThread>
#include <QTimer>
#include "Variable.h"
#include <QMutex>
#include <QHash>
class SerialWorker : public QObject
{
    Q_OBJECT
public:
    explicit SerialWorker(QObject *parent = nullptr);
    ~SerialWorker();

    Q_INVOKABLE void startSerialPort(const QString &portName,const int buadRate,
                                     const QString checkStr,const int dataBit, const int stopBit);
    Q_INVOKABLE void stopSerialPort();

signals:
    void serialStatu(bool flag);
    void dataReceived(const QString &data);//数据接收信号
    void errorOccurred(const QString &error);//错误信号
    void writeData(const QString &data);//写数据信号
    void debugPrintf(QString text);
    void firewareMsg(QByteArray &dat);
    void ProgressBar_Range(int maxValue);
    void ProgressBar_value(int value);
    void SendMsgRssi(const QByteArray &dat);
    void SendMsgRssi2(quint16 N, quint8 ch1_r, quint16 ch1_val, quint8 ch2_r, quint16 ch2_val, quint8 ch3_r, quint16 ch3_val, quint32 arg);
public slots:
    void handlerWriteData(const QByteArray &data);//写数据槽函数
    void changeRecvMode(bool arg);
    void changeHFshowMode(bool arg);
    void changeLFshowMode(bool arg);
    void updateslot(QString filePath);
    void InitProjectMsg(const QStringList &data);

private slots:
    void handlerReadyRead();//处理串口接收数据函数
    void Timer_Elapsed();
    //void delayTimer_Elapsed();

private:
    QSerialPort *serial;//QSerialPort对象指针
    QTimer *timer;//定时器成员变量
    QTimer *delayTimer;
    QStringList debugBuffer;//缓存解析后的数据
    QMutex debugMutex;
    SerialVar serialVar;
    bool OnlyShowAscii;
    bool NoHFlag;
    bool NoLFlag;
    struct OnlyShowAsciiStruct
    {
        uint8_t timeout;
        QString buf;
    };
    OnlyShowAsciiStruct  OnlyShowAsciistruct = {0,nullptr};

private:
    void serialValInit();
    uint8_t calculateXOR(QByteArray &dat, uint16_t len);
    void dataProcess(QByteArray &dat);
    void keyCodeProcess(QByteArray &dat);
    void LfCodeProcess(QByteArray &dat);
    void Send_DataPacket(const QByteArray &dat, bool ack);

/*******************************************************/
    QString updatePath;
    struct UpdateVar updateVar;
    bool Open_File(QString path);
    void Auto_Update();
    void fireware_DataProcess(uint8_t Code, QByteArray &dat);
    void Flash_Erasy(uint32_t size);

/*******************************************************/
    QStringList ProjectVal;
};

#endif // SERIALWORKER_H
