#ifndef MRK3LINK_H
#define MRK3LINK_H

#include <QObject>
#include <QWidget>
#include <QProcess>
#include <QPlainTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>

class MRK3Link : public QWidget
{
    Q_OBJECT
public:
    explicit MRK3Link(QWidget *parent = nullptr);
    ~MRK3Link();
private:
    void setupUI(void);
    void setupSlots(void);

private slots:
    // 当程序有输出时触发
    void onReadyReadStandardOutput();
    void read_data();

    //复位
    void on_btn_reset_clicked();
    //复位
    void on_bnt_download_TestErom_clicked();
    //复位
    void on_bnt_download_TestUlp_clicked();

    void on_bnt_rulp_clicked();

    void on_bnt_clear_clicked();

    void on_bnt_send_clicked();

    void on_bnt_erase_clicked();

    // 当程序有错误输出时触发
    void onReadyReadStandardError();
    // 当按钮被点击时触发
    void onSendCommand();
    // 当进程结束时触发
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    // 当进程发生错误时触发
    void onProcessError(QProcess::ProcessError error);
signals:

private:
    QPlainTextEdit *outputEdit;
    QPushButton *bnt_reset,*bnt_download_TestErom,*bnt_download_TestUlp,*bnt_rulp,*bnt_clear,*bnt_send,*bnt_erase;

    QLineEdit *LineEidt_Msg;
    // 进程对象
    QProcess *process;
    void Send_MRK3Link(QString cmd);
};

#endif // MRK3LINK_H
