#ifndef OTHERWIDGET_H
#define OTHERWIDGET_H

#include <QObject>
#include <QWidget>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QPlainTextEdit>
#include "serialworker.h"
class otherwidget : public QWidget
{
    Q_OBJECT
public:
    explicit otherwidget(SerialWorker *serialWorker,QWidget *parent = nullptr);


private:
    void setupUI(void);
    void setupSlots(void);

private slots:
    void bt_convert_clicked();
    void bt_testFre_clicked();

private:
    SerialWorker *m_serialWorker;//串口工作类对象

    QGroupBox *addKeyGroupBox, *testGroupBox;
    //分区一
    QLabel *lb_keyname,*lb_register0,*lb_register1,*lb_register2,*lb_register3;
    QLineEdit *ledit_keyname,*ledit_register0,*ledit_register1,*ledit_register2,*ledit_register3;
    QPlainTextEdit *pEdit_output;
    QPushButton *bt_addKey,*bt_addPke,*bt_convert;
    //分区二
    QLabel *lb_path1,*lb_path2,*lb_ContinuesameFre,*lb_interValTime;
    QLineEdit *ledit_path1,*ledit_path2,*ledit_ContinuesameFre,*ledit_interValTime;
    QPushButton *bt_testFre;
private:
    double RegisValToFreq(uint16_t FREQCON0, uint16_t FREQCON1, bool FIXDIV_DIV2_EN);
    double RegisValBRG(uint16_t baud);
    float calcRfPout(uint8_t aml, uint8_t amh, uint8_t pa_power, uint8_t pa_power_max);
    void showNotification(QWidget *parent, const QString &message, int duration);
    QByteArray changeTestProcess();
    double calculateFrequencyDeviation(uint8_t fdevMant, uint8_t fdevExp, double fRef, bool isDiv2En);
};

#endif // OTHERWIDGET_H
