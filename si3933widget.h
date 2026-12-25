#ifndef SI3933WIDGET_H
#define SI3933WIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include "Variable.h"
class Si3933widget : public QWidget
{
    Q_OBJECT
public:
    explicit Si3933widget(QWidget *parent = nullptr);

private:
    void setupUI(void);
    void setupSlots(void);

private slots:
    void bt_setup_clicked();
    void bt_resetRSSI_clicked();//
    void bt_clearAwakeup_clicked();//
    void bt_resetRegister_clicked();//
    void bt_readRegister_clicked();//
    void bt_writeRegister_clicked();//
    void bt_readRSSI_clicked();//
    void bt_Mode_clicked();


signals:
    void sendSi3933Msg(uint8_t addr,uint8_t value);
    void sendSi3933Command(Enum_Si3933 command);
    void sendSi3933ReadRegister(uint8_t index);

private:

    QGroupBox *controlGroupBox, *setupGroupBox, *nkown1GroupBox, *nkown2GroupBox;
    //分区一
    QLabel *lb_register,*lb_value;
    QComboBox *cbb_register;
    QLineEdit *ledit_value;
    QPushButton *bt_setup, *bt_resetRSSI, *bt_clearAwakeup,
        *bt_resetRegister, *bt_readRegister, *bt_writeRegister, *bt_readRSSI,*bt_Mode;


};

#endif // SI3933WIDGET_H
