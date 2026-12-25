#ifndef FILEOPERATION_H
#define FILEOPERATION_H
#include <QString>
#include <QList>

class fileOperation
{
public:
    fileOperation();
    ~fileOperation();

    void processFile(const QString &filePath, QList<QByteArray> &dataBlocks);
    int splitFile_SaveRight(const QString &inputFilePath,
                            const QString &outputFilePath,
                            const QString &delimiter);
private:
    struct DataEntry{
      double time;
      QString value;
    };
};

#endif // FILEOPERATION_H
