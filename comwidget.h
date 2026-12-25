#ifndef COMWIDGET_H
#define COMWIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QGroupBox>
#include <QTextEdit>
#include <QCheckBox>
#include <QPushButton>
#include "serialworker.h"
#include <QThread>


class comWidget : public QWidget
{
    Q_OBJECT
public:
    explicit comWidget(SerialWorker *m_serialWoker, QWidget *parent = nullptr);
    ~comWidget();

signals:

private slots:
    void on_btn_Swith_clicked();
    void on_btn_flash_clicked();
    void on_assciiCheckBox_stateChanged(int arg1);
    void on_btn_recvClear_clicked();
    void on_btn_cal_float_clicked();

    void handlerSerialState(bool flag);
    void handlerDataReceived(const QString &data);
    void handlerDataSend(const QString &data);
    void handlerError(const QString &error);

    void noHFCheckBox_stateChanged(int arg1);
    void noLFCheckBox_stateChanged(int arg1);
    void assciiCheckBox_stateChanged(int arg1);


private:
    void setupUI();
    void populateSerialPorts();//自动检查com口
    void setupSlots();

public:
    bool getAssciiFlag();
private:
    QGroupBox *controlGroupBox, *sendGroupBox, *recvGroupBox;
    QComboBox *comComboBox, *baudComboxBox, *checkComboBox, *dataComboxBox, *stopComboBox, *floatComboxBox;
    QPushButton *btn_Swith, *btn_flash, *btn_send, *btn_sendClear, *btn_recvClear,*btn_cal_float;
    QTextEdit *sendShowTextEdit, *sendTextEdit, *recvTextEdit;
    QCheckBox *noLFCheckBox, *noHFCheckBox, *assciiCheckBox;

    SerialWorker *serialworker;
    bool assciiFlag = false;

    float custom_buf_to_float24(uint8_t buf[3]);
};

#endif // COMWIDGET_H
