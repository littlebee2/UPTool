#include "codehighlighter.h"

CodeHighlighter::CodeHighlighter(QTextDocument *parent) : QSyntaxHighlighter(parent)
{
    setupRegex();
    extractVariables();
    isExtractionPhase = false;
}

void CodeHighlighter::highlightBlock(const QString &text)
{
//    // 第一遍只提取变量，不着色
//    if (isExtractionPhase)
//        return;

    // 高亮关键字
    QRegularExpressionMatch keywordMatch;
    int posInBlock = 0;

    while ((keywordMatch = keywordRegex.match(text, posInBlock)).hasMatch()) {
        QTextCharFormat format;
        format.setForeground(Qt::darkBlue);
        format.setFontWeight(QFont::Bold);

        setFormat(keywordMatch.capturedStart(), keywordMatch.capturedLength(), format);

        posInBlock = keywordMatch.capturedEnd();
    }

    // 高亮变量
    for (const QString &var : variables) {
        QRegularExpression varRegex(var);  // 精确匹配变量名

        QRegularExpressionMatch varMatch;
        posInBlock = 0;

        while ((varMatch = varRegex.match(text, posInBlock)).hasMatch()) {
            QTextCharFormat format;
            format.setForeground(Qt::darkRed);
            format.setFontWeight(QFont::Bold);
            setFormat(varMatch.capturedStart(), varMatch.capturedLength(), format);

            posInBlock = varMatch.capturedEnd();
        }
    }

    // 高亮函数名
        for (const QString &func : functions) {
            QRegularExpression funcRegex("\\b" + QRegularExpression::escape(func) + "\\b");  // 精确匹配函数名
            QRegularExpressionMatch funcMatch;
            posInBlock = 0;
            while ((funcMatch = funcRegex.match(text, posInBlock)).hasMatch()) {
                QTextCharFormat format;
                format.setForeground(Qt::darkGreen);   // 使用绿色高亮函数名
                format.setFontWeight(QFont::Bold);
                setFormat(funcMatch.capturedStart(), funcMatch.capturedLength(), format);
                posInBlock = funcMatch.capturedEnd();
            }
        }
}

void CodeHighlighter::setupRegex()
{
    // 匹配关键字
    keywordRegex = QRegularExpression(R"(int|float|double|char|bool|uint8_t|uint16_t|uint32_t|phcaiKEyLLGenFunc_RssiChannel_t|phcaiKEyLLGenFunc_RssiRange_t)");

    // 匹配变量声明语句，提取变量名（支持带等号的初始化）
    variableDeclarationRegex = QRegularExpression(
                R"((?:int|float|double|char|bool|uint8_t|uint16_t|uint32_t|phcaiKEyLLGenFunc_RssiChannel_t|phcaiKEyLLGenFunc_RssiRange_t)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*(?:=|;$))");
    functionDefinitionRegex = QRegularExpression(
        R"((?:int|float|double|char|bool|void|uint8_t|uint16_t|uint32_t|phcaiKEyLLGenFunc_RssiChannel_t|phcaiKEyLLGenFunc_RssiRange_t)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*$$[^)]*$$)"
    );
}

void CodeHighlighter::extractVariables()
{
    QTextCursor cursor(document()->begin());
    if (cursor.isNull()) return;

    int blockCount = document()->blockCount();
    for (int i = 0; i < blockCount; ++i)
    {
        QTextBlock block = document()->findBlockByNumber(i);
        QString text = block.text();

        QRegularExpressionMatch match;
        int posInBlock = 0;

        while ((match = variableDeclarationRegex.match(text, posInBlock)).hasMatch())
        {
            QString varName = match.captured(1);
            if (!variables.contains(varName))
                variables.append(varName);

            posInBlock = match.capturedEnd();
        }
        // 匹配函数定义
        while ((match = functionDefinitionRegex.match(text, posInBlock)).hasMatch())
        {
            QString funcName = match.captured(1);  // 捕获组1是函数名
            if (!functions.contains(funcName))
                functions.append(funcName);
            posInBlock = match.capturedEnd();
        }
    }
}
