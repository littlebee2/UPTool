#ifndef CN200WIDGET_H
#define CN200WIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QTableWidget>
#include "sqlitedb.h"

class CN200Widget : public QWidget
{
    Q_OBJECT
public:
    explicit CN200Widget(QWidget *parent = nullptr);

private slots:
    void bnt_addtableRow_clicked();

private:
    void setupUI(void);
    void setupSQL(void);
    void setupSlots(void);
    void tableAppendOneRow(QString ProjectName,
                           QString MODULATION,
                           QString ENCODING,
                           QString BAUDRATE,
                           QString FRAMELEN,
                           QString PREADSTEP,
                           QString STEPHIGH0,
                           QString STEPHIGL0,
                           QString STEPHIGH1,
                           QString STEPHIGL1,
                           QString STEPHIGH2,
                           QString STEPHIGL2,
                           QString STEPHIGH3,
                           QString STEPHIGL3,
                           QString STEPHIGH4,
                           QString STEPHIGL4,
                           QString HEADFILEPATH,
                           QString ProjectPath);

    void bnt_sqladd_clicked();//添加数据库

private:
    QPushButton *btn_check, *btn_add, *btn_del, *btn_xiugai, *btn_addCow;
    QTableWidget *tableWidget;

    sqliteDb *db1;

};

#endif // CN200WIDGET_H
