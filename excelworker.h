#ifndef EXCELWORKER_H
#define EXCELWORKER_H
#include "./QXlsx/header/xlsxdocument.h"
#include <QObject>

class excelworker : public QObject
{
    Q_OBJECT
public:
    explicit excelworker(QObject *parent = nullptr);

public slots:
    // 1. 初始化 Excel 文件（在线程启动时调用）
    void initExcel(const QString &filePath, bool writeHeader = true);

    // 2. 接收数据并写入（通过信号槽调用）
    void writeData(const QByteArray &data);
    void writeData2(quint16 N, quint8 ch1_r, quint16 ch1_val, quint8 ch2_r, quint16 ch2_val, quint8 ch3_r, quint16 ch3_val, quint32 arg);
    // 3. 结束并保存
    void saveAndClose();


private:
    QXlsx::Document *m_xlsx;
    int m_currentRow;
};

#endif // EXCELWORKER_H
