#include "fastplaintextedit.h"
#include <QTextCursor>
#include <QMimeData>
FastPlainTextEdit::FastPlainTextEdit(QWidget *parent) : QPlainTextEdit(parent)
{

}

void FastPlainTextEdit::insertFromMimeData(const QMimeData *source)
{
    if(source && source->hasText())
    {
        QString text = source->text();
        const int THRSHOLD = 10*1024;
        if(text.size() > THRSHOLD)
        {
            setUndoRedoEnabled(false);
            setUpdatesEnabled(false);
            blockSignals(true);

            QTextCursor cursor = textCursor();
            cursor.insertText(text);
            setTextCursor(cursor);

            blockSignals(false);
            setUpdatesEnabled(true);
            setUndoRedoEnabled(true);

            emit textChanged();
            return;
        }
    }

    //小文本走默认行为
    QPlainTextEdit::insertFromMimeData(source);
}
