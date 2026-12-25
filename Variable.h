#ifndef VARIABLE_H
#define VARIABLE_H
#include <QStringList>
#include <QString>
#define SERIAL_RX_BUF_SIZE      2000    //串口接收缓冲区
#define COMMUNICATE_TX_HEAD     0x5A    //发送头
#define COMMUNICATE_RX_HEAD     0xA5    //接收头
#define COMMUNICAT_MIN_SIZE     6

#define EVETN_CODE_KEYCODE          0x00		//钥匙功能码
    #define CMD_KEYCODE_CONFIG      0x00 //配置钥匙编号
    #define CMD_KEYCODE_QUERY		0x01 //查询钥匙编号
    #define CMD_KEYCODE_REPORT      0x02 //上报
    #define CMD_KEYCODE_PKETEST     0x03 //测试PKE
    #define CMD_KEYCODE_Test        0x04//测试频率模式
    #define CMD_KEYCODE_ERROR       0xFF //错误上报



#define EVENT_CODE_LF               0X01    //低频功能码
    #define CMD_LF_REPORT             0x00 //主动上报
    #define CMD_LF_CONFIG             0x01//配置寄存器
    #define CMD_LF_COMMAND            0x02//发送命令
    #define CMD_LF_READRIGSTER        0x03//读取寄存器
    #define CMD_LF_OPENORCLOSE        0x04

#define EVENT_CODE_DFU                         0x02
    #define DFU_QUERY                   0x00
    #define DFU_ENTER                   0x01
    #define DFU_ERASY                   0x02
    #define DFU_DATA                    0x03
    #define DFU_EXIT                    0x04


//#define KEY_ID_COUNT        45
//const QStringList keyArray = {"7291", "2943","2465","3611","3721","9251","2512","3243","3189",
//                             "2492", "3099","5803","2674", "6437", "9133","2534","13751","2663","11581",
//                             "7931","6847","17657","15503", "3723","4543","4109","11519","7865","15811","7123","9223","4019"
//                             ,"3581","3685","9567","14727","4421","10399","9263","4827","16749","5299","4815","12249","21673"};

//串口信息结构体
struct SerialVar
{
    uint8_t     timeOut;
    uint32_t    len;//接收到的长度
    uint32_t    rxHead;
    uint32_t    rxTail;
    uint8_t     rxBuf[SERIAL_RX_BUF_SIZE];
};

enum MODULATION
{
  FSK = 0,
  ASK
};

const QStringList filePath =
{
    "D:\\chenrufu_manger\\SVN_K2\\crf\\TestTool\\CG-TestTool\\LocgicFile\\K2_File\\1.txt",
    "D:\\chenrufu_manger\\SVN_K2\\crf\\TestTool\\CG-TestTool\\LocgicFile\\K2_File\\K2_File2.txt",
    "D:\\chenrufu_manger\\SVN_K2\\crf\\TestTool\\CG-TestTool\\LocgicFile\\K2_File\\tmp.txt",
};

typedef enum
{
    COMMAND_RESETRSSI = 0,
    COMMAND_CLEARWAKEUP,
    COMMAND_DEFAULT,
    COMMAND_NEWMODE,
    COMMAND_OLDMODE
}Enum_Si3933;

enum UpdateStep
{
    UPDATE_STEP_START = 0,
    UPDATE_STEP_DFU_UPDATE,
    UPDATE_STEP_FLASH_ERASY,
    UPDATE_STEP_DATA_PROGRAM,
    UPDATE_STEP_COMPLETE
};

#define DFU_SINGLE_PACKET_SIZE      240
struct UpdateVar
{
    UpdateStep step;
    uint32_t totalPacket;
    uint32_t nowPacket;
    uint32_t size;
    QByteArray dat;
    uint8_t count;
};

extern uint8_t registerBuff[22];


#pragma pack(push, 1) // 关键：告诉编译器按 1 字节对齐，不要自动填充空隙
struct RssiFrame {
    uint16_t Norse;      // 对应 Bytes 0-1 (Little-Endian)

    uint8_t  CH1_Range;     // 对应 Byte 2
    uint16_t CH1_Val;      // 对应 Bytes 3-4 (Little-Endian)

    uint8_t  CH2_Range;     // 对应 Byte 5
    uint16_t CH2_Val;    // 对应 Bytes 6-7 (Little-Endian)

    uint8_t  CH3_Range;   // 对应 Byte 8
    uint16_t CH3_Val;      // 对应 Bytes 9-10 (Little-Endian)

    uint32_t Vag;      // 对应 Bytes 11-14 (Little-Endian)
    uint8_t  pad;       // 对应 Byte 15 (通常是 0xFE)
};
#pragma pack(pop)
// 2. 注册元类型 (如果是跨线程信号槽，必须加这一行)
#endif // VARIABLE_H
