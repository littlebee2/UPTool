#include "excelworker.h"

excelworker::excelworker(QObject *parent) : QObject(parent)
{
    m_xlsx = nullptr;
    m_currentRow = 1;
}

void excelworker::initExcel(const QString &filePath, bool writeHeader)
{
    m_xlsx = new QXlsx::Document(filePath);

    // 如果是新文件，写入表头
    if (writeHeader)
    {
        // 写入表头（加粗）
        QXlsx::Format headerFormat;
        headerFormat.setFontBold(true);

        m_xlsx->write(1, 1, "底噪", headerFormat);
        m_xlsx->write(1, 2, "CH1_增益", headerFormat);
        m_xlsx->write(1, 3, "CH1_强度", headerFormat);
        m_xlsx->write(1, 4, "CH2_增益", headerFormat);
        m_xlsx->write(1, 5, "CH2_强度", headerFormat);
        m_xlsx->write(1, 6, "CH3_增益", headerFormat);
        m_xlsx->write(1, 7, "CH3_强度", headerFormat);
        m_xlsx->write(1, 8, "均值强度", headerFormat);
        m_currentRow = 2; // 数据从第 2 行开始
    }
}

void excelworker::writeData(const QByteArray &data)
{
    if (!m_xlsx) return;
    if(data.length() == 12 && static_cast<uint8_t>(data.at(0xB)) == 0xFE)
    {
        // 写入数据
        // 注意：这里直接访问成员，因为结构体是紧凑的
        m_xlsx->write(m_currentRow, 1, static_cast<uint16_t>((static_cast<uint8_t>(data[1]) << 8) | (static_cast<uint8_t>(data[0]))));

        m_xlsx->write(m_currentRow, 2, static_cast<uint8_t>( data[2]));
        m_xlsx->write(m_currentRow, 3, static_cast<uint16_t>((static_cast<uint8_t>(data[4]) << 8) | (static_cast<uint8_t>(data[3]))));

        m_xlsx->write(m_currentRow, 4, static_cast<uint8_t>( data[5]));
        m_xlsx->write(m_currentRow, 5, static_cast<uint16_t>((static_cast<uint8_t>(data[7]) << 8) | (static_cast<uint8_t>(data[6]))));

        m_xlsx->write(m_currentRow, 6, static_cast<uint8_t>( data[8]));
        m_xlsx->write(m_currentRow, 7, static_cast<uint16_t>((static_cast<uint8_t>(data[0xA]) << 8) | (static_cast<uint8_t>(data[9]))));

        m_xlsx->write(m_currentRow, 8, 0);//已删除

        m_currentRow++;
    }
}

void excelworker::writeData2(quint16 N, quint8 ch1_r, quint16 ch1_val, quint8 ch2_r, quint16 ch2_val, quint8 ch3_r, quint16 ch3_val, quint32 arg)
{
    if (!m_xlsx) return;
    // 写入数据
    // 注意：这里直接访问成员，因为结构体是紧凑的
    m_xlsx->write(m_currentRow, 1, N);

    m_xlsx->write(m_currentRow, 2, ch1_r);
    m_xlsx->write(m_currentRow, 3, ch1_val);

    m_xlsx->write(m_currentRow, 4, ch2_r);
    m_xlsx->write(m_currentRow, 5, ch2_val);

    m_xlsx->write(m_currentRow, 6, ch3_r);
    m_xlsx->write(m_currentRow, 7, ch3_val);

    m_xlsx->write(m_currentRow, 8, arg);

    m_currentRow++;
}


void excelworker::saveAndClose()
{
    if (m_xlsx) {
            m_xlsx->save();
            delete m_xlsx;
            m_xlsx = nullptr;
        }
}
