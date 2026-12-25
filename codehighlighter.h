#ifndef CODEHIGHLIGHTER_H
#define CODEHIGHLIGHTER_H
#include <QSyntaxHighlighter>
#include <QTextDocument>
#include <QRegularExpression>
#include <QVector>
class CodeHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT
public:
    CodeHighlighter(QTextDocument *parent);

protected:
   void highlightBlock(const QString &text)override;

private:
    bool isExtractionPhase;     // 控制是否是第一遍（只提取不着色）
    QStringList variables;      // 存储所有变量名
    QStringList functions;      // 新增：存储所有函数名
    QRegularExpression keywordRegex;
    QRegularExpression variableDeclarationRegex;
    QRegularExpression functionDefinitionRegex;
    void setupRegex();
    void extractVariables();
};

#endif // CODEHIGHLIGHTER_H
