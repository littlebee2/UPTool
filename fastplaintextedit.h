#ifndef FASTPLAINTEXTEDIT_H
#define FASTPLAINTEXTEDIT_H
#include <QPlainTextEdit>

class FastPlainTextEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit FastPlainTextEdit(QWidget *parent = nullptr);

protected:
    void insertFromMimeData(const QMimeData *source) override;
};

#endif // FASTPLAINTEXTEDIT_H
