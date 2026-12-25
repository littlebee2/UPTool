#ifndef MASTERWIDGET_H
#define MASTERWIDGET_H

#include <QWidget>
#include <QButtonGroup>
#include <QTextEdit>
#include <QTableWidget>
#include <QStackedWidget>
#include "serialworker.h"
#include <QThread>
#include "comwidget.h"
#include "sqlitedb.h"
#include "controlwidget.h"
#include "si3933widget.h"
#include "otherwidget.h"
#include "testfilewidget.h"
#include "updatawidget.h"
#include "excelworker.h"
#include <QMenu>
#include <QHash>
#include "projectlistwidget.h"
#include "cn200widget.h"
#include "calwidget.h"
enum {checkSQL = 0, updateSQL, delSQL, addSQL, addOneRow, checkKey, changeKey, SyncCode,OpenFilePath,ExportUlp,TestRssi,clearDebugText,downloadtest};
class MasterWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MasterWidget(QWidget *parent = nullptr);
    ~MasterWidget();

protected:
    void contextMenuEvent(QContextMenuEvent* event);


private:
    void setupUI(void);
    void setupSQL(void);
    void setupSlots(void);

    void showNotification(QWidget *parent, const QString &message, int duration = 500);

    void getresourceFilePath(const QString &resourcePath);
private slots:
    void buttonClicked();  // 导航按钮单击事件

    void bnt_sqlcheck_clicked();//查询数据库
    void bnt_sqlupdate_clicked();//更新数据库
    void bnt_sqldel_clicked();//删除数据库
    void bnt_sqladd_clicked();//添加数据库
    void bnt_addtableRow_clicked();//添加一行
    void bnt_checkKey_clicked();//查询钥匙号
    void bnt_changekey_clicked();//切换钥匙
    void bnt_SyncCode_clicked();//测试pke
    void bnt_OpenFilePath_clicked();
    void bnt_ExportUlp_clicked();
    void bnt_TestRssi_clicked();
    void bnt_textEditPartOne_clicked();//清空
    void bnt_downloadEROM_clicked();

    void showToolTip(const QModelIndex &index);

    void handlerError(const QString &error);
    void handlerDebugRecived(const QString &dat);

    void recvSi3933Msg(uint8_t addr, uint8_t value);

    void recvSi3933Command(Enum_Si3933 command);

    void recvSi3933ReadRegister(uint8_t index);

    void RecvSaveTxt(int i);
    void RecvTxtCompare();
    void recvSaveOpareUlp();
    void SplitrowUlpData(QStringList filePaths);

signals:
    void sendCompare(const QString &filePath1, const QString &filePath2);
    void dataReady(const QByteArray &data);
private:
    //分区1
    sqliteDb *db;
    QButtonGroup *btnPartOneGroup;


    QButtonGroup *btnPartOneGroup1;

    QTextEdit *textEditPartOne;
    QTableWidget *tableWidgetPartOne;

    QStackedWidget *partOneStackWidget;

    void clearTableWidget();
    void adjustTableColumns();
    void tableAppendOneRow(QString ProjectName,
                           QString MODULATION,
                           QString ENCODING,
                           QString BAUDRATE,
                           QString HEADFILEPATH,
                           QString DESCRIBE);
    QByteArray changeKeyProcess(int currentRow);

    QByteArray TestPKEProcess(int currentRow);

    void SplitUlpData();

    QStringList ProcessSplitUlpData();//从工程中分离ULP
    //分区2
    QButtonGroup *btnPartTowGroup;

    //分区3
    QStackedWidget* stackedWidget;

    //串口
    SerialWorker *m_serialWorker;//串口工作类对象
    QThread *workerThread;//工作线程对象

    // 成员变量管理线程
    QThread *m_thread = nullptr;
    excelworker *m_worker = nullptr;

    //窗口
    comWidget *comwidget;
    controlWidget *controlwidget;
    Si3933widget *si3933Widget;
    otherwidget *otherWidget;
    TestFileWidget *testFilewidget;
    updatawidget* upDatewidget;
    CN200Widget *cn200widget;
    CalWidget *calwidget;

    QStringList ProjectVal;

    // 右键退出和窗口移动
    QMenu* mExitMenu;   // 右键退出的菜单
    QAction* mExitAct;  // 退出的行为

    QMenu* mlockMenu;
    QAction* mlockAct;
    bool dbFlag;
    ProjectListWidget *m_listWidget;
    QStringList mockdatabaseData();
};

#endif // MASTERWIDGET_H
