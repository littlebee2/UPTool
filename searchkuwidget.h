#ifndef SEARCHKUWIDGET_H
#define SEARCHKUWIDGET_H

#include <QWidget>
#include <QTextEdit>
#include <QStackedWidget>
#include <QLineEdit>
#include <QPushButton>
#include "codehighlighter.h"
#include <QStringListModel>
#include <QListView>
#include <QLabel>
class searchKuwidget : public QWidget
{
    Q_OBJECT
public:
    explicit searchKuwidget(QWidget *parent = nullptr);

private:
    void setupUI(void);
    void setupSlots(void);
    void setupValue();
    void loadFile(QTextEdit *textEdit, QString fileName);

private slots:
    void searchEdit_OnTextChange(const QString &text);
    void listView_onItemClicked(const QModelIndex &index);
private:
    QLineEdit *searchEdit;
    QStringListModel *model;
    QListView *listView;
    QStringList allNames;
    QLabel *imageLable;
    QStackedWidget *stackedWidget;

    //显示代码
    QTextEdit *codeEditor;
    QPushButton *btnCodeBrowse;

    CodeHighlighter *codeHighlighter;



};

#endif // SEARCHKUWIDGET_H
