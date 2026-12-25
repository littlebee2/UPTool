#ifndef UPDATAWIDGET_H
#define UPDATAWIDGET_H

#include <QWidget>
#include <QSlider>
#include <QGroupBox>
#include "QLabel"
#include "QLineEdit"
#include "QPushButton"
#include "QProgressBar"
#include "Variable.h"
#include "serialworker.h"
class updatawidget : public QWidget
{
    Q_OBJECT
public:
    explicit updatawidget(QWidget *parent = nullptr);
    ~updatawidget();

private:
    void setupUI(void);
    void setupSlots(void);

signals:
    void Debug_Printf(QString str);
    void AutoUpateSig(QString filePath);

private slots:
    void on_bt_OpenFile_clicked();
    void on_bt_update_clicked();
    void on_bt_stopUpdate_clicked();
    void on_bt_ulpOpreate_clicked();

public slots:
    void ProgressBar_Update(int value);
    void ProgressBar_setRange(int maxValue);
private:
    int progress;

    QGroupBox *updateGroupBox, *nknownGroupBox;
    //分区1
    QLabel *lb_updatePath, *lb_crc,*lb_progress;
    QLineEdit *lineEdit_updatePath, *lineEdit_crc;
    QProgressBar *ProgressBar;
    QPushButton *bt_OpenFile,*bt_update,*bt_stopUpdate,*bt_ulpOpreate;

    uint8_t calculateXOR(QByteArray &dat, uint16_t len);
    QString selectBinFile();
    bool Open_File(QString path);
    void Auto_Update();
    void Update_Start();
    void Flash_Erasy(uint32_t size);
    void UpdateMode_Exit();
};

#endif // UPDATAWIDGET_H
