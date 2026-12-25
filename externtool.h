#ifndef EXTERNTOOL_H
#define EXTERNTOOL_H
#include <QProcess>

class ExternTool
{
public:
    ExternTool();

    void compareFileWithExternalTool(const QString &filePath1,const QString &filePath2);
    void mrk3LinkExternalTool();
};

#endif // EXTERNTOOL_H
