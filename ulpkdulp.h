#ifndef ULPKDULP_H
#define ULPKDULP_H

// =============================================================================
// ulpkdulp.h -- Intel HEX (ULP.hex) <-> KD-ULP raw binary (.kdulp) 的 Qt 版本
//
// 移植说明：
//   * 只依赖 QtCore（QString / QByteArray / QFile），不需要 QtWidgets
//   * 普通 C++ 类，没有 Q_OBJECT，因此不需要 moc；把 .h/.cpp 加进你的 .pro 即可
//   * 如果你的上位机需要信号槽进度反馈，可自行给类加 Q_OBJECT 后运行 moc
//
// 格式规则（实测 1208 个 .kdulp 样本）：
//   1) .kdulp 是恰好 2048 字节的裸二进制，无地址记录、无校验和
//   2) 转换时把末 4 字节回填为开头 4 字节
//   3) 开头 4 字节随钥匙变化（E6 19 DB 03 / E2 13 81 23 / E3 3E 0E 4C ...），
//      绝不可写死，必须取自源文件
//   4) HEX 中未覆盖的字节补 0xFF；超出 2048 字节的地址视为错误
// =============================================================================

#include <QByteArray>
#include <QString>

struct UlptoKdulpResult {
    bool ok;            // 成功为 true
    QByteArray data;    // 成功时恒为 2048 字节
    QString error;      // 失败原因
    int line;           // 出错的 HEX 行号，0 表示文件级错误
    UlptoKdulpResult() : ok(false), line(0) {}
};

class UlptoKdulp
{
public:
    enum { ULP_SIZE = 2048 };

    // ---- 正向转换 ----

    // Intel HEX 文本 -> 2048 字节原始数据（尚未做尾部回填）
    static UlptoKdulpResult parseIntelHex(const QByteArray &hexText);

    // 原始数据 -> .kdulp 格式（末 4 字节回填首 4 字节）
    static QByteArray toKdulp(const QByteArray &raw);

    // 一步转换：HEX 文本 -> .kdulp
    static UlptoKdulpResult hexToKdulp(const QByteArray &hexText);

    // 一步转换：文件路径 -> .kdulp（自动读文件）
    static UlptoKdulpResult convertFile(const QString &hexPath);

    // ---- 反向转换 / 辅助 ----

    // .kdulp -> Intel HEX 文本
    static QByteArray kdulpToHex(const QByteArray &kdulp, int bytesPerLine = 16);

    // 往返自检：hex -> kdulp -> hex -> kdulp 是否字节级一致
    static bool roundTripStable(const QByteArray &hexText);

    // 默认输出路径：与输入文件同目录、同主文件名，仅把后缀换成 .kdulp
    // 例如 D:/xxx/ulp.hex -> D:/xxx/ulp.kdulp
    static QString defaultKdulpPath(const QString &hexPath);

    static bool readFile(const QString &path, QByteArray &out);
    static bool writeFile(const QString &path, const QByteArray &data);

    // 调试显示，如 "E6 19 DB 03"；maxBytes < 0 表示全部
    static QString toHexString(const QByteArray &data, int maxBytes = -1);

private:
    struct Record {
        quint8 count;
        quint8 type;
        quint8 checksum;
        quint16 addr;
        QByteArray payload;
        Record() : count(0), type(0), checksum(0), addr(0) {}
    };

    static int hexVal(char c);
    static bool parseRecord(const QByteArray &line, Record &rec, QString &err);
    static QByteArray makeHexRecord(quint16 addr, quint8 type, const char *data, int len);
};

#endif // ULPKDULP_H
