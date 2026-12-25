#include "ulpkdulp.h"

#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QList>
#include <QStringList>
#include <QChar>

#include <cstdio>
#include <algorithm>

int UlptoKdulp::hexVal(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

// 解析单条 Intel HEX 记录：:LLAAAATT<DD...>CC
// 校验：LL + AAAA高 + AAAA低 + TT + 所有DD + CC 的低 8 位 == 0
bool UlptoKdulp::parseRecord(const QByteArray &raw, Record &rec, QString &err)
{
    const QByteArray line = raw.trimmed();
    if (line.isEmpty()) {
        err = QStringLiteral("empty record");
        return false;
    }
    if (line.at(0) != ':') {
        err = QStringLiteral("record does not start with ':'");
        return false;
    }
    if (line.size() < 11) {
        err = QStringLiteral("record too short");
        return false;
    }
    if (((line.size() - 1) % 2) != 0) {
        err = QStringLiteral("odd number of hex digits");
        return false;
    }

    const auto getByte = [&line](int pos) -> int {
        const int hi = hexVal(line.at(pos));
        const int lo = hexVal(line.at(pos + 1));
        return (hi < 0 || lo < 0) ? -1 : ((hi << 4) | lo);
    };

    const int c  = getByte(1);
    const int ah = getByte(3);
    const int al = getByte(5);
    const int t  = getByte(7);
    if (c < 0 || ah < 0 || al < 0 || t < 0) {
        err = QStringLiteral("invalid hex digit in record header");
        return false;
    }

    const int expected = 1 + 2 + 4 + 2 + c * 2 + 2;
    if (line.size() != expected) {
        err = QStringLiteral("record length does not match byte count");
        return false;
    }

    QByteArray bytes;
    bytes.reserve(expected / 2);
    for (int p = 1; p < line.size(); p += 2) {
        const int v = getByte(p);
        if (v < 0) {
            err = QStringLiteral("invalid hex digit in record body");
            return false;
        }
        bytes.append(char(quint8(v)));
    }

    unsigned sum = 0;
    for (int i = 0; i < bytes.size(); ++i)
        sum += quint8(bytes.at(i));
    if ((sum & 0xFFu) != 0) {
        err = QStringLiteral("checksum mismatch");
        return false;
    }

    rec.count    = quint8(bytes.at(0));
    rec.addr     = quint16((quint8(bytes.at(1)) << 8) | quint8(bytes.at(2)));
    rec.type     = quint8(bytes.at(3));
    rec.checksum = quint8(bytes.at(bytes.size() - 1));
    rec.payload  = bytes.mid(4, bytes.size() - 5);
    return true;
}

UlptoKdulpResult UlptoKdulp::parseIntelHex(const QByteArray &hexText)
{
    UlptoKdulpResult r;
    r.data = QByteArray(ULP_SIZE, char(0xFF));   // 未覆盖区按 ULP 惯例填 0xFF

    quint32 base = 0;
    const QList<QByteArray> lines = hexText.split('\n');

    for (int i = 0; i < lines.size(); ++i) {
        if (lines.at(i).trimmed().isEmpty())
            continue;

        Record rec;
        QString err;
        if (!parseRecord(lines.at(i), rec, err)) {
            r.error = err;
            r.line = i + 1;
            return r;
        }

        switch (rec.type) {
        case 0x00: { // 数据记录
            const quint32 start = base + quint32(rec.addr);
            const int len = rec.payload.size();
            if (len > 0 && start + quint32(len) > quint32(ULP_SIZE)) {
                r.error = QStringLiteral("data address 0x%1 exceeds ULP_SIZE")
                              .arg(start, 0, 16);
                r.line = i + 1;
                return r;
            }
            for (int j = 0; j < len; ++j)
                r.data[int(start) + j] = rec.payload.at(j);
            break;
        }
        case 0x01: // EOF
            r.ok = true;
            return r;
        case 0x02: // 扩展段地址
        case 0x04: { // 扩展线性地址
            if (rec.payload.size() < 2) {
                r.error = QStringLiteral("extended address record needs 2 bytes");
                r.line = i + 1;
                return r;
            }
            const quint32 seg = (quint32(quint8(rec.payload.at(0))) << 8)
                              | quint32(quint8(rec.payload.at(1)));
            base = (rec.type == 0x02) ? (seg << 4) : (seg << 16);
            break;
        }
        case 0x03: // 起始段地址
        case 0x05: // 起始线性地址
            break;  // ULP 数据不需要，忽略
        default:
            r.error = QStringLiteral("unsupported record type 0x%1")
                          .arg(quint32(rec.type), 0, 16);
            r.line = i + 1;
            return r;
        }
    }

    // 有些工具不写 EOF 记录，只要数据完整就接受
    r.ok = true;
    return r;
}

QByteArray UlptoKdulp::toKdulp(const QByteArray &raw)
{
    QByteArray out = raw.left(ULP_SIZE);
    if (out.size() < ULP_SIZE)
        out.append(QByteArray(ULP_SIZE - out.size(), char(0xFF)));

    // 格式关键：末 4 字节回填首标记（不写死魔数）
    for (int i = 0; i < 4; ++i)
        out[ULP_SIZE - 4 + i] = out[i];
    return out;
}

UlptoKdulpResult UlptoKdulp::hexToKdulp(const QByteArray &hexText)
{
    UlptoKdulpResult r = parseIntelHex(hexText);
    if (!r.ok)
        return r;
    r.data = toKdulp(r.data);
    return r;
}

UlptoKdulpResult UlptoKdulp::convertFile(const QString &hexPath)
{
    QByteArray text;
    if (!readFile(hexPath, text)) {
        UlptoKdulpResult r;
        r.error = QStringLiteral("cannot open input file: %1").arg(hexPath);
        return r;
    }
    return hexToKdulp(text);
}

QByteArray UlptoKdulp::makeHexRecord(quint16 addr, quint8 type,
                                     const char *data, int len)
{
    unsigned sum = unsigned(len) + (addr >> 8) + (addr & 0xFFu) + unsigned(type);
    char buf[16];
    QByteArray out;

    std::snprintf(buf, sizeof(buf), ":%02X%04X%02X",
                  unsigned(len), unsigned(addr), unsigned(type));
    out.append(buf);

    for (int i = 0; i < len; ++i) {
        const unsigned v = quint8(data[i]);
        sum += v;
        std::snprintf(buf, sizeof(buf), "%02X", v);
        out.append(buf);
    }

    std::snprintf(buf, sizeof(buf), "%02X", (0x100u - (sum & 0xFFu)) & 0xFFu);
    out.append(buf);
    return out;
}

QByteArray UlptoKdulp::kdulpToHex(const QByteArray &kdulp, int bytesPerLine)
{
    if (bytesPerLine <= 0)
        bytesPerLine = 16;

    QByteArray out;
    const int n = std::min(kdulp.size(), int(ULP_SIZE));
    for (int off = 0; off < n; off += bytesPerLine) {
        const int len = std::min(bytesPerLine, n - off);
        out.append(makeHexRecord(quint16(off), 0x00, kdulp.constData() + off, len));
        out.append('\n');
    }
    out.append(":00000001FF\n");
    return out;
}

bool UlptoKdulp::roundTripStable(const QByteArray &hexText)
{
    const UlptoKdulpResult a = hexToKdulp(hexText);
    if (!a.ok)
        return false;
    const QByteArray back = kdulpToHex(a.data);
    const UlptoKdulpResult b = hexToKdulp(back);
    return b.ok && b.data == a.data;
}

QString UlptoKdulp::defaultKdulpPath(const QString &hexPath)
{
    const QFileInfo fi(hexPath);

    // completeBaseName 只去掉最后一个后缀：a.b.hex -> a.b（baseName 会得到 a）
    QString base = fi.completeBaseName();
    if (base.isEmpty())
        base = QStringLiteral("ulp");

    // 只传文件名时落到当前工作目录，否则用输入文件所在目录
    QDir dir = fi.absolutePath().isEmpty() ? QDir::current()
                                           : QDir(fi.absolutePath());
    return dir.absoluteFilePath(base + QStringLiteral(".kdulp"));
}

bool UlptoKdulp::readFile(const QString &path, QByteArray &out)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return false;
    out = f.readAll();
    return true;
}

bool UlptoKdulp::writeFile(const QString &path, const QByteArray &data)
{
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    return f.write(data) == data.size();
}

QString UlptoKdulp::toHexString(const QByteArray &data, int maxBytes)
{
    const int n = (maxBytes < 0 || maxBytes > data.size()) ? data.size() : maxBytes;
    QStringList parts;
    parts.reserve(n);
    for (int i = 0; i < n; ++i)
        parts.append(QStringLiteral("%1").arg(quint8(data.at(i)), 2, 16, QChar('0')).toUpper());
    return parts.join(QLatin1Char(' '));
}
